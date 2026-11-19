#include "stdafx.h"
#include "UIWindow.h"
#include "UIFrameWindow.h"
#include "UIFrameLineWnd.h"
#include "UIDialogWnd.h"
#include "../HUDManager.h"
#include "../GamePersistent.h"
#include "UILabel.h"
#include "UIMMShniaga.h"
#include "UITextureMaster.h"
#include "UIScrollView.h"
#include "UIProgressBar.h"
#include "MMSound.h"
#include "UIOptionsItem.h"
#include "UIPdaWnd.h"

CFontManager& mngr() { return *(UI()->Font()); }

// hud font
CGameFont* GetFontSmall() { return mngr().pFontSmall; }
CGameFont* GetFontMedium() { return mngr().pFontMedium; }

CGameFont* GetFontDI() { return mngr().pFontDI; }

// шрифты для интерфейса
CGameFont* GetFontGraffiti19Russian() { return mngr().pFontGraffiti19Russian; }
CGameFont* GetFontGraffiti22Russian() { return mngr().pFontGraffiti22Russian; }

CGameFont* GetFontLetterica16Russian() { return mngr().pFontLetterica16Russian; }
CGameFont* GetFontLetterica18Russian() { return mngr().pFontLetterica18Russian; }

CGameFont* GetFontGraffiti32Russian() { return mngr().pFontGraffiti32Russian; }
CGameFont* GetFontGraffiti40Russian() { return mngr().pFontGraffiti40Russian; }
CGameFont* GetFontGraffiti50Russian() { return mngr().pFontGraffiti50Russian; }

CGameFont* GetFontLetterica25() { return mngr().pFontLetterica25; }

CGameFont* GetFontArial14() { return mngr().pFontArial14; }
CGameFont* GetFontArial21() { return mngr().pFontArial21; }

CGameFont* GetFontCustom(LPCSTR section) { return mngr().InitializeCustomFont(section); }

int GetARGB(u16 a, u16 r, u16 g, u16 b) { return color_argb(a, r, g, b); }

Frect get_texture_rect(LPCSTR icon_name) { return CUITextureMaster::GetTextureRect(icon_name); }

LPCSTR get_texture_name(LPCSTR icon_name) { return CUITextureMaster::GetTextureFileName(icon_name); }

TEX_INFO get_texture_info(LPCSTR name, LPCSTR def_name) { return CUITextureMaster::FindItem(name, def_name); }

template <typename T>
T* wnd_object_cast(CUIWindow* wnd)
{
    return smart_cast<T*>(wnd);
}

LPCSTR OptionItemEntry_script(CUIWindow* self)
{
    if (auto* optionItem = smart_cast<CUIOptionsItem*>(self))
    {
        return optionItem->GetEntry();
    }
    return nullptr;
}

#include "UIButton.h"
using namespace luabind;

void CUIWindow::create_ui_snd(ref_sound& S, LPCSTR fName)
{
    S.destroy();

    if (fName && fName[0])
        ::Sound->create(S, fName, st_Effect, sg_SourceType);
}

void CUIWindow::script_register(lua_State* L)
{
    module(L)[(def("GetARGB", &GetARGB),

              def("GetFontSmall", &GetFontSmall), def("GetFontMedium", &GetFontMedium), def("GetFontDI", &GetFontDI), def("GetFontGraffiti19Russian", &GetFontGraffiti19Russian),
              def("GetFontGraffiti22Russian", &GetFontGraffiti22Russian), def("GetFontLetterica16Russian", &GetFontLetterica16Russian),
              def("GetFontLetterica18Russian", &GetFontLetterica18Russian), def("GetFontGraffiti32Russian", &GetFontGraffiti32Russian),
              def("GetFontGraffiti40Russian", &GetFontGraffiti40Russian), def("GetFontGraffiti50Russian", &GetFontGraffiti50Russian), def("GetFontArial14", &GetFontArial14),
              def("GetFontArial21", &GetFontArial21), def("GetFontLetterica25", &GetFontLetterica25), def("GetFontCustom", &GetFontCustom),

              class_<TEX_INFO>("TEX_INFO").def("get_file_name", &TEX_INFO::get_file_name).def("get_rect", &TEX_INFO::get_rect),

              def("GetTextureName", &get_texture_name), def("GetTextureRect", &get_texture_rect), def("GetTextureInfo", &get_texture_info),

              class_<CUIWindow>("CUIWindow")
                  .def(constructor<>())
                  .def("AttachChild", &CUIWindow::AttachChild, adopt<2>())
                  .def("DetachChild", &CUIWindow::DetachChild)
                  .def("DetachAll", &CUIWindow::DetachAll)
                  .def("SetAutoDelete", &CUIWindow::SetAutoDelete)
                  .def("IsAutoDelete", &CUIWindow::IsAutoDelete)

                  .def("SetWndRect", (void(CUIWindow::*)(Frect)) & CUIWindow::SetWndRect_script)
                  .def("SetWndRect", (void(CUIWindow::*)(float, float, float, float)) & CUIWindow::SetWndRect_script)
                  .def("Init", (void(CUIWindow::*)(float, float, float, float)) & CUIWindow::Init)
                  .def("Init", (void(CUIWindow::*)(Frect*)) & CUIWindow::Init)
                  .def("GetWndPos", &CUIWindow::GetWndPos)
                  .def("SetWndPos", (void(CUIWindow::*)(float, float)) & CUIWindow::SetWndPos)
                  .def("SetWndSize", (void(CUIWindow::*)(float, float)) & CUIWindow::SetWndSize)
                  .def("GetWidth", &CUIWindow::GetWidth)
                  .def("SetWidth", &CUIWindow::SetWidth)
                  .def("GetHeight", &CUIWindow::GetHeight)
                  .def("SetHeight", &CUIWindow::SetHeight)

                  .def("GetPosTop", &CUIWindow::GetPosTop)
                  .def("GetPosLeft", &CUIWindow::GetPosLeft)

                  .def("Enable", &CUIWindow::Enable)
                  .def("IsEnabled", &CUIWindow::IsEnabled)
                  .def("Show", &CUIWindow::Show)
                  .def("IsShown", &CUIWindow::IsShown)
                  .def("SetFont", &CUIWindow::SetFont)
                  .def("GetFont", &CUIWindow::GetFont)

                  .def("DetachFromParent", &CUIWindow::DetachFromParent)

                  .def("WindowName", &CUIWindow::WindowName_script)
                  .def("SetWindowName", &CUIWindow::SetWindowName)
                  .def("SetPPMode", &CUIWindow::SetPPMode)
                  .def("ResetPPMode", &CUIWindow::ResetPPMode)

                  .def("GetMousePosX", &CUIWindow::GetMousePosX)
                  .def("GetMousePosY", &CUIWindow::GetMousePosY)
                  .def("GetParent", &CUIWindow::GetParent)
                  .def("GetWndRect", (void(CUIWindow::*)(Frect&)) & CUIWindow::GetWndRect_script)
                  .def("IsChild", &CUIWindow::IsChild)
                  .def("FindChild", (CUIWindow * (CUIWindow::*)(LPCSTR)) & CUIWindow::FindChild)
                  .def("GetButton", &wnd_object_cast<CUIButton>)
                  .def("GetCUIStatic", &wnd_object_cast<CUIStatic>)
                  .def("GetProgressBar", &wnd_object_cast<CUIProgressBar>)
                  .def("GetPdaWnd", &wnd_object_cast<CUIPdaWnd>)
                  .def("GetAbsoluteRect", (void(CUIWindow::*)(Frect&)) & CUIWindow::GetAbsoluteRect)
                  .def("BringToTop", &CUIWindow::BringToTop)
                  .def("BringToBottom", &CUIWindow::BringToBottom)
                  .def("BringAllToTop", &CUIWindow::BringAllToTop)
                  .def("SetPriority", &CUIWindow::SetPriority)
                  .def("GetPriority", &CUIWindow::GetPriority)
                  .def("SortByPriority", &CUIWindow::SortByPriority)
                  .def("GetOptionItemEntry", &OptionItemEntry_script),

              class_<CDialogHolder>("CDialogHolder")
                  .def("MainInputReceiver", &CDialogHolder::MainInputReceiver)
                  .def("start_stop_menu", &CDialogHolder::StartStopMenu)
                  .def("AddDialogToRender", &CDialogHolder::AddDialogToRender)
                  .def("RemoveDialogToRender", &CDialogHolder::RemoveDialogToRender),

              class_<CUIDialogWnd, CUIWindow>("CUIDialogWnd").def("GetHolder", &CUIDialogWnd::GetHolder).def("SetHolder", &CUIDialogWnd::SetHolder),

              class_<CUIFrameWindow, CUIWindow>("CUIFrameWindow")
                  .def(constructor<>())
                  .def("SetWidth", &CUIFrameWindow::SetWidth)
                  .def("SetHeight", &CUIFrameWindow::SetHeight)
                  .def("SetColor", &CUIFrameWindow::SetColor)
                  .def("GetTitleStatic", &CUIFrameWindow::GetTitleStatic)
                  .def("Init", (void(CUIFrameWindow::*)(LPCSTR, float, float, float, float)) & CUIFrameWindow::Init),

              class_<CUIFrameLineWnd, CUIWindow>("CUIFrameLineWnd")
                  .def(constructor<>())
                  .def("SetWidth", &CUIFrameLineWnd::SetWidth)
                  .def("SetHeight", &CUIFrameLineWnd::SetHeight)
                  .def("SetOrientation", &CUIFrameLineWnd::SetOrientation)
                  .def("SetColor", &CUIFrameLineWnd::SetColor)
                  .def("GetTitleStatic", &CUIFrameLineWnd::GetTitleStatic)
                  .def("Init", (void(CUIFrameLineWnd::*)(LPCSTR, float, float, float, float, bool)) & CUIFrameLineWnd::Init),

              class_<CUILabel, CUIFrameLineWnd>("CUILabel").def(constructor<>()).def("SetText", &CUILabel::SetText).def("GetText", &CUILabel::GetText),

              class_<CUIMMShniaga, CUIWindow>("CUIMMShniaga")
                  .def("SetVisibleMagnifier", &CUIMMShniaga::SetVisibleMagnifier)
                  .def("SetMusic", [](CUIMMShniaga* self, const char* filename) { self->m_sound->SetMusic(filename); }),

              class_<CUIScrollView, CUIWindow>("CUIScrollView")
                  .def(constructor<>())
                  .def("AddWindow", &CUIScrollView::AddWindow)
                  .def("RemoveWindow", &CUIScrollView::RemoveWindow)
                  .def("Clear", &CUIScrollView::Clear)
                  .def("ScrollToBegin", &CUIScrollView::ScrollToBegin)
                  .def("ScrollToEnd", &CUIScrollView::ScrollToEnd)
                  .def("GetMinScrollPos", &CUIScrollView::GetMinScrollPos)
                  .def("GetMaxScrollPos", &CUIScrollView::GetMaxScrollPos)
                  .def("GetCurrentScrollPos", &CUIScrollView::GetCurrentScrollPos)
                  .def("SetScrollPos", &CUIScrollView::SetScrollPos)
                  .def("ForceUpdate", &CUIScrollView::ForceUpdate)
                  .def("ForceScrollPos", &CUIScrollView::ForceScrollPosition)
                  .def("GetDesiredChildWidth", &CUIScrollView::GetDesiredChildWidth)
                  .def("GetPadSize", &CUIScrollView::GetPadSize)
                  .def("GetHorizIndent", &CUIScrollView::GetHorizIndent)
                  .def("GetVertIndent", &CUIScrollView::GetVertIndent),

              class_<CUIPdaWnd, CUIWindow>("CUIPdaWnd")
                   .def(constructor<>())
                   .def("GetActiveTabIdx", &CUIPdaWnd::GetActiveSubdialog)
                   .def("SetActiveTabIdx", &CUIPdaWnd::SetActiveSubdialog)
                   .def("SetForceRenderUI", &CUIPdaWnd::SetForceRenderUI)
                   .def("IsForceRenderUI", &CUIPdaWnd::IsForceRenderUI),


              //		.def("",						&CUIFrameLineWnd::)
              //		.def("",						&CUIFrameLineWnd::)
              //		.def("",						&CUIFrameLineWnd::)

              class_<enum_exporter<EUIMessages>>("ui_events")
                  .enum_("events")[(
                      // CUIWindow
                      value("WINDOW_LBUTTON_DOWN", int(WINDOW_LBUTTON_DOWN)), value("WINDOW_RBUTTON_DOWN", int(WINDOW_RBUTTON_DOWN)),
                      value("WINDOW_LBUTTON_UP", int(WINDOW_LBUTTON_UP)), value("WINDOW_RBUTTON_UP", int(WINDOW_RBUTTON_UP)), value("WINDOW_MOUSE_MOVE", int(WINDOW_MOUSE_MOVE)),
                      value("WINDOW_LBUTTON_DB_CLICK", int(WINDOW_LBUTTON_DB_CLICK)), value("WINDOW_KEY_PRESSED", int(WINDOW_KEY_PRESSED)),
                      value("WINDOW_KEY_RELEASED", int(WINDOW_KEY_RELEASED)), value("WINDOW_MOUSE_CAPTURE_LOST", int(WINDOW_MOUSE_CAPTURE_LOST)),
                      value("WINDOW_KEYBOARD_CAPTURE_LOST", int(WINDOW_KEYBOARD_CAPTURE_LOST)),
                      value("WINDOW_MOUSE_WHEEL_UP", int(WINDOW_MOUSE_WHEEL_UP)), value("WINDOW_MOUSE_WHEEL_DOWN", int(WINDOW_MOUSE_WHEEL_DOWN)),

                      // CUIStatic
                      value("STATIC_FOCUS_RECEIVED", int(STATIC_FOCUS_RECEIVED)), value("STATIC_FOCUS_LOST", int(STATIC_FOCUS_LOST)),

                      // CUIButton
                      value("BUTTON_CLICKED", int(BUTTON_CLICKED)), value("BUTTON_DOWN", int(BUTTON_DOWN)),

                      // CUITabControl
                      value("TAB_CHANGED", int(TAB_CHANGED)),

                      // CUICustomEdit
                      value("EDIT_TEXT_CHANGED", int(EDIT_TEXT_CHANGED)), value("EDIT_TEXT_COMMIT", int(EDIT_TEXT_COMMIT)),

                      // CUICheckButton
                      value("CHECK_BUTTON_SET", int(CHECK_BUTTON_SET)), value("CHECK_BUTTON_RESET", int(CHECK_BUTTON_RESET)),

                      // CUITrackBar
                      value("TRACKBAR_CHANGED", int(TRACKBAR_CHANGED)),

    // CUIRadioButton
#pragma todo("KRodin: ивент RADIOBUTTON_SET нигде не вызывается. Надо доделать по необходимости.")
                      value("RADIOBUTTON_SET", int(RADIOBUTTON_SET)),

                      // CUIScrollBox
                      value("SCROLLBOX_MOVE", int(SCROLLBOX_MOVE)),

                      // CUIScrollBar
                      value("SCROLLBAR_VSCROLL", int(SCROLLBAR_VSCROLL)), value("SCROLLBAR_HSCROLL", int(SCROLLBAR_HSCROLL)),

                      // CUIListWnd
                      value("LIST_ITEM_CLICKED", int(LIST_ITEM_CLICKED)), value("LIST_ITEM_SELECT", int(LIST_ITEM_SELECT)),

                      // CUIMessageBox
                      value("MESSAGE_BOX_OK_CLICKED", int(MESSAGE_BOX_OK_CLICKED)), value("MESSAGE_BOX_YES_CLICKED", int(MESSAGE_BOX_YES_CLICKED)),
                      value("MESSAGE_BOX_NO_CLICKED", int(MESSAGE_BOX_NO_CLICKED)), value("MESSAGE_BOX_CANCEL_CLICKED", int(MESSAGE_BOX_CANCEL_CLICKED)),
                      value("MESSAGE_BOX_QUIT_GAME_CLICKED", int(MESSAGE_BOX_QUIT_GAME_CLICKED)), value("MESSAGE_BOX_QUIT_WIN_CLICKED", int(MESSAGE_BOX_QUIT_WIN_CLICKED)),

                      // CUITalkDialogWnd
                      value("TALK_DIALOG_QUESTION_CLICKED", int(TALK_DIALOG_QUESTION_CLICKED))
                      )])];
}
