#include "stdafx.h"
#include "UIPdaWnd.h"
#include "../Pda.h"

#include "UIInventoryUtilities.h"

#include "../HUDManager.h"

#include "../actor.h"
#include "player_hud.h"
#include "../../xr_3da/XR_IOConsole.h"
#include "inventory.h"
#include "UIScriptWnd.h"

CUIPdaWnd::CUIPdaWnd()
{
    last_cursor_pos.set(UI_BASE_WIDTH / 2.f, UI_BASE_HEIGHT / 2.f);
    Init();
}

//////////////////////////////////////////////////////////////////////////

void CUIPdaWnd::Init() { CUIWindow::Init(0, 0, UI_BASE_WIDTH, UI_BASE_HEIGHT); }

bool CUIPdaWnd::OnMouse(float x, float y, EUIMessages mouse_action)
{
    switch (mouse_action)
    {
    case WINDOW_LBUTTON_DOWN:
    // case WINDOW_RBUTTON_DOWN:
    case WINDOW_LBUTTON_UP:
        // case WINDOW_RBUTTON_UP:
        {
            if (auto pda = Actor()->GetPDA())
            {
                if (pda->IsPending())
                    return true;

                if (mouse_action == WINDOW_LBUTTON_DOWN)
                    bButtonL = true;
                // else if (mouse_action == WINDOW_RBUTTON_DOWN)
                //	bButtonR = true;
                else if (mouse_action == WINDOW_LBUTTON_UP)
                    bButtonL = false;
                // else if (mouse_action == WINDOW_RBUTTON_UP)
                //	bButtonR = false;
            }
            break;
        }
    case WINDOW_RBUTTON_DOWN:
        if (auto pda = Actor()->GetPDA(); pda && pda->Is3DPDA() && psActorFlags.test(AF_3D_PDA))
        {
            pda->OnZoomOut();
            HUD().GetUI()->SetMainInputReceiver(nullptr, false);
            return true;
        }
        break;
    }

    CUIDialogWnd::OnMouse(x, y, mouse_action);
    return true; // always true because StopAnyMove() == false
}

void CUIPdaWnd::MouseMovement(float x, float y)
{
    CPda* pda = Actor()->GetPDA();
    if (!pda)
        return;

    if (pda->ThumbAnimsAllowed())
    {
        if (!pda->IsZoomed() || pda->IsPending())
            return;

        static u32 DeltaUpdTG{}, SavedClickTime{};

        if (Device.dwTimeGlobal < DeltaUpdTG)
            return;

        const xr_string last_thumb_anim_name = pda->thumb_anim_name;

        constexpr float PDA_CURSOR_MOVE_TREASURE = 2.f;
        if (std::abs(x) < PDA_CURSOR_MOVE_TREASURE && std::abs(y) < PDA_CURSOR_MOVE_TREASURE)
        {
            pda->thumb_anim_name = (pda->thumb_anim_name.empty() && SavedClickTime != m_dwLastClickTime) ? "_click" : "";
        }
        else
        {
            const float gyp = std::sqrt(x * x + y * y);
            float angle = std::asin(std::clamp(y / gyp, -1.0f, 1.0f));
            if (negative(x))
                angle = M_PI - angle;
            if (negative(angle))
                angle = angle + 2.0f * M_PI;

            if (angle >= 0.393f && angle < 1.18f)
                pda->thumb_anim_name = "_down_right";
            else if (angle >= 1.18f && angle < 1.96f)
                pda->thumb_anim_name = "_down";
            else if (angle >= 1.96f && angle < 2.74f)
                pda->thumb_anim_name = "_down_left";
            else if (angle >= 2.74f && angle < 3.53f)
                pda->thumb_anim_name = "_left";
            else if (angle >= 3.53f && angle < 4.32f)
                pda->thumb_anim_name = "_up_left";
            else if (angle >= 4.32f && angle < 5.10f)
                pda->thumb_anim_name = "_up";
            else if (angle >= 5.10f && angle < 5.89f)
                pda->thumb_anim_name = "_up_right";
            else
                pda->thumb_anim_name = "_right";
        }

        if (last_thumb_anim_name == pda->thumb_anim_name)
            return;

        DeltaUpdTG = Device.dwTimeGlobal + 117;
        SavedClickTime = m_dwLastClickTime;

        pda->PlayAnimIdle();
        return;
    }

    x *= .1f;
    y *= .1f;
    clamp(x, -.15f, .15f);
    clamp(y, -.15f, .15f);

    if (_abs(x) < .05f)
        x = 0.f;

    if (_abs(y) < .05f)
        y = 0.f;

    bool buttonpressed = (bButtonL || bButtonR);

    target_buttonpress = (buttonpressed ? -.0015f : 0.f);
    target_joystickrot.set(x * -.75f, 0.f, y * .75f);

    x += y * pda->m_thumb_rot[0];
    y += x * pda->m_thumb_rot[1];

    g_player_hud->target_thumb0rot.set(y * .15f, y * -.05f, (x * -.15f) + (buttonpressed ? .002f : 0.f));
    g_player_hud->target_thumb01rot.set(0.f, 0.f, (x * -.25f) + (buttonpressed ? .01f : 0.f));
    g_player_hud->target_thumb02rot.set(0.f, 0.f, (x * .75f) + (buttonpressed ? .025f : 0.f));
}

void CUIPdaWnd::Show()
{
    InventoryUtilities::SendInfoToActor("ui_pda");
    inherited::Show();
}

void CUIPdaWnd::Hide()
{
    inherited::Hide();
    InventoryUtilities::SendInfoToActor("ui_pda_hide");
}

void CUIPdaWnd::Draw()
{
    static u32 last_frame{};
    if (last_frame == Device.dwFrame)
        return;
    last_frame = Device.dwFrame;

    inherited::Draw();
}

bool CUIPdaWnd::OnKeyboard(int dik, EUIMessages keyboard_action)
{
    if (WINDOW_KEY_PRESSED == keyboard_action && IsShown())
    {
        if (psActorFlags.test(AF_3D_PDA))
        {
            CPda* pda = Actor()->GetPDA();
            if (pda && pda->Is3DPDA())
            {
                EGameActions action = get_binded_action(dik);

                if (action == kQUIT) // "Hack" to make Esc key open main menu instead of simply hiding the PDA UI
                {
                    if (pda->GetState() == CPda::eHiding || pda->GetState() == CPda::eHidden)
                    {
                        Console->Execute("main_menu");
                        return false;
                    }
                    else if (pda->IsZoomed())
                    {
                        pda->OnZoomOut();
                        HUD().GetUI()->SetMainInputReceiver(nullptr, false);
                        return true;
                    }
                    else
                    {
                        Actor()->inventory().Activate(NO_ACTIVE_SLOT);
                        return true;
                    }
                }
            }
        }
    }
    return inherited::OnKeyboard(dik, keyboard_action);
}
