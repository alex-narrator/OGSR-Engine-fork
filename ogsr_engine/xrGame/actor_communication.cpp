#include "stdafx.h"
#include "actor.h"
#include "UIGameSP.h"
#include "UI.h"
#include "PDA.h"
#include "HUDManager.h"
#include "level.h"
#include "string_table.h"
#include "PhraseDialog.h"
#include "character_info.h"
#include "relation_registry.h"
#include "ai_space.h"
#include "alife_simulator.h"
#include "alife_registry_container.h"
#include "script_game_object.h"
#include "game_cl_base.h"
#include "xrServer.h"
#include "xrServer_Objects_ALife_Monsters.h"
#include "alife_registry_wrappers.h"
#include "map_manager.h"
#include "ui/UITalkWnd.h"
#include "game_object_space.h"
#include "script_callback_ex.h"
#include "encyclopedia_article.h"
#include "GameTaskManager.h"
#include "GameTaskdefs.h"
#include "infoportion.h"
#include "ai/monsters/basemonster/base_monster.h"
#include "ai/trader/ai_trader.h"
#include "CustomDetector.h"
#include "inventory.h"

void CActor::AddEncyclopediaArticle(const CInfoPortion* info_portion, bool revert) const
{
    VERIFY(info_portion);
    auto& article_vector = encyclopedia_registry->registry().objects();

    auto last_end = article_vector.end();
    for (const auto& id : (revert ? info_portion->Articles() : info_portion->ArticlesDisable()))
    {
        last_end = std::remove_if(article_vector.begin(), last_end, [&](const auto& it) { return it.article_id == id; });
    }
    article_vector.erase(last_end, article_vector.end());

    if (!revert)
    {
        for (const auto& id : info_portion->Articles())
        {
            const auto it = std::find_if(article_vector.begin(), article_vector.end(), [&id](const auto& it) { return it.article_id == id; });

            if (it != article_vector.end())
                continue;

            CEncyclopediaArticle article;
            article.Load(id);

            ARTICLE_DATA::EArticleType _atype = article.data()->articleType;
            article_vector.emplace_back(id, Level().GetGameTime(), _atype);

            callback(GameObject::eArticleInfo)(lua_game_object(), article.data()->group.c_str(), article.data()->name.c_str(), _atype, article.data()->text.c_str());
        }
    }
}

void CActor::AddGameTask(const CInfoPortion* info_portion) const
{
    VERIFY(info_portion);

    if (info_portion->GameTasks().empty())
        return;
    for (TASK_ID_VECTOR::const_iterator it = info_portion->GameTasks().begin(); it != info_portion->GameTasks().end(); it++)
    {
        GameTaskManager().GiveGameTaskToActor(*it, 0);
    }
}

bool CActor::OnReceiveInfo(shared_str info_id) const
{
    if (!CInventoryOwner::OnReceiveInfo(info_id))
        return false;

    CInfoPortion info_portion;
    info_portion.Load(info_id);

    AddEncyclopediaArticle(&info_portion);
    AddGameTask(&info_portion);

    callback(GameObject::eInventoryInfo)(lua_game_object(), *info_id);

    if (!HUD().GetUI())
        return false;
    //только если находимся в режиме single
    CUIGameSP* pGameSP = smart_cast<CUIGameSP*>(HUD().GetUI()->UIGame());
    if (!pGameSP)
        return false;

    if (pGameSP->TalkMenu->IsShown())
    {
        pGameSP->TalkMenu->NeedUpdateQuestions();
    }

    return true;
}

void CActor::OnDisableInfo(shared_str info_id) const
{
    CInventoryOwner::OnDisableInfo(info_id);

    if (Core.Features.test(xrCore::Feature::remove_articles_on_disable_info))
    {
        CInfoPortion info_portion;
        info_portion.Load(info_id);
        AddEncyclopediaArticle(&info_portion, true);
    }

    if (!HUD().GetUI())
        return;

    //только если находимся в режиме single
    CUIGameSP* pGameSP = smart_cast<CUIGameSP*>(HUD().GetUI()->UIGame());
    if (!pGameSP)
        return;

    if (pGameSP->TalkMenu->IsShown())
        pGameSP->TalkMenu->NeedUpdateQuestions();
}

void CActor::ReceivePhrase(DIALOG_SHARED_PTR& phrase_dialog)
{
    //только если находимся в режиме single
    CUIGameSP* pGameSP = smart_cast<CUIGameSP*>(HUD().GetUI()->UIGame());
    if (!pGameSP)
        return;

    if (pGameSP->TalkMenu->IsShown())
        pGameSP->TalkMenu->NeedUpdateQuestions();

    CPhraseDialogManager::ReceivePhrase(phrase_dialog);
}

void CActor::UpdateAvailableDialogs(CPhraseDialogManager* partner)
{
    m_AvailableDialogs.clear();
    m_CheckedDialogs.clear();

    if (CInventoryOwner::m_known_info_registry->registry().objects_ptr())
    {
        for (KNOWN_INFO_VECTOR::const_iterator it = CInventoryOwner::m_known_info_registry->registry().objects_ptr()->begin();
             CInventoryOwner::m_known_info_registry->registry().objects_ptr()->end() != it; ++it)
        {
            //подгрузить кусочек информации с которым мы работаем
            CInfoPortion info_portion;
            info_portion.Load((*it).info_id);

            for (u32 i = 0; i < info_portion.DialogNames().size(); i++)
                AddAvailableDialog(*info_portion.DialogNames()[i], partner);
        }
    }

    //добавить актерский диалог собеседника
    CInventoryOwner* pInvOwnerPartner = smart_cast<CInventoryOwner*>(partner);
    VERIFY(pInvOwnerPartner);

    for (u32 i = 0; i < pInvOwnerPartner->CharacterInfo().ActorDialogs().size(); i++)
        AddAvailableDialog(pInvOwnerPartner->CharacterInfo().ActorDialogs()[i], partner);

    CPhraseDialogManager::UpdateAvailableDialogs(partner);
}

void CActor::TryToTalk()
{
    VERIFY(m_pPersonWeLookingAt);

    if (!IsTalking())
    {
        RunTalkDialog(m_pPersonWeLookingAt);
    }
}

void CActor::RunTalkDialog(CInventoryOwner* talk_partner)
{
    //предложить поговорить с нами
    if (talk_partner->OfferTalk(this))
    {
        StartTalk(talk_partner);
        //только если находимся в режиме single
        CUIGameSP* pGameSP = smart_cast<CUIGameSP*>(HUD().GetUI()->UIGame());
        if (pGameSP)
        {
            if (pGameSP->MainInputReceiver())
                Game().StartStopMenu(pGameSP->MainInputReceiver(), true);
            pGameSP->StartTalk();
        }
    }
}

void CActor::StartTalk(CInventoryOwner* talk_partner, bool)
{
    if (auto det = smart_cast<CCustomDetector*>(inventory().ItemFromSlot(DETECTOR_SLOT)))
        det->Hide(true);

    CInventoryOwner::StartTalk(talk_partner);
}
/*
void CActor::UpdateContact		(u16 contact_id)
{
    if(ID() == contact_id) return;

    TALK_CONTACT_VECTOR& contacts = contacts_registry->registry().objects();
    for(TALK_CONTACT_VECTOR_IT it = contacts.begin(); contacts.end() != it; ++it)
        if((*it).id == contact_id) break;

    if(contacts.end() == it)
    {
        TALK_CONTACT_DATA contact_data(contact_id, Level().GetGameTime());
        contacts.push_back(contact_data);
    }
    else
    {
        (*it).time = Level().GetGameTime();
    }
}
*/
void CActor::NewPdaContact(CInventoryOwner* pInvOwner)
{
    Level().MapManager().AddRelationLocation(pInvOwner);

    callback(GameObject::eOnPDAContactAdd)(pInvOwner->object_id());
}

void CActor::LostPdaContact(CInventoryOwner* pInvOwner)
{
    CGameObject* GO = smart_cast<CGameObject*>(pInvOwner);
    if (GO)
    {
        for (int t = ALife::eRelationTypeFriend; t < ALife::eRelationTypeLast; ++t)
        {
            ALife::ERelationType tt = (ALife::ERelationType)t;
            Level().MapManager().RemoveMapLocation(RELATION_REGISTRY().GetSpotName(tt), GO->ID());
        }
        Level().MapManager().RemoveMapLocation("deadbody_location", GO->ID());
    };

    callback(GameObject::eOnPDAContactRemove)(pInvOwner->object_id());
}

bool CActor::OnDialogSoundHandlerStart(CInventoryOwner* inv_owner, LPCSTR phrase)
{
    CAI_Trader* trader = smart_cast<CAI_Trader*>(inv_owner);
    if (!trader)
        return false;

    trader->dialog_sound_start(phrase);
    return true;
}
bool CActor::OnDialogSoundHandlerStop(CInventoryOwner* inv_owner)
{
    CAI_Trader* trader = smart_cast<CAI_Trader*>(inv_owner);
    if (!trader)
        return false;

    trader->dialog_sound_stop();
    return true;
}
