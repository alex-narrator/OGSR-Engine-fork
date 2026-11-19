#pragma once

template <typename T>
struct CWrapperBase : public T, public luabind::wrap_base
{
    typedef T inherited;
    typedef CWrapperBase<T> self_type;

    virtual bool OnKeyboard(int dik, EUIMessages keyboard_action) { return luabind::call_member<bool>(this, "OnKeyboard", dik, keyboard_action); }
    static bool OnKeyboard_static(inherited* ptr, int dik, EUIMessages keyboard_action) { return ptr->self_type::inherited::OnKeyboard(dik, keyboard_action); }

    virtual bool OnKeyboardHold(int dik) { return luabind::call_member<bool>(this, "OnKeyboardHold", dik); }
    static bool OnKeyboardHold_static(inherited* ptr, int dik) { return ptr->self_type::inherited::OnKeyboardHold(dik); }

    virtual bool OnMouse(float x, float y, EUIMessages mouse_action) { return luabind::call_member<bool>(this, "OnMouse", x, y, mouse_action); }
    static bool OnMouse_static(inherited* ptr, float x, float y, EUIMessages mouse_action) { return ptr->self_type::inherited::OnMouse(x, y, mouse_action); }

    virtual void Update() { luabind::call_member<void>(this, "Update"); }
    static void Update_static(inherited* ptr) { ptr->self_type::inherited::Update(); }

    virtual bool StopAnyMove() { return luabind::call_member<bool>(this, "StopAnyMove"); }
    static bool StopAnyMove_static(inherited* ptr) { return ptr->self_type::inherited::StopAnyMove(); }

    virtual bool Dispatch(int cmd, int param) { return luabind::call_member<bool>(this, "Dispatch", cmd, param); }
    static bool Dispatch_static(inherited* ptr, int cmd, int param) { return ptr->self_type::inherited::Dispatch(cmd, param); }
};

typedef CWrapperBase<CUIDialogWndEx> WrapType;
typedef CUIDialogWndEx BaseType;

template <typename T>
IC T* CUIDialogWndEx::GetControl(LPCSTR name)
{
    shared_str n = name;
    CUIWindow* pWnd = FindChild(n);
    if (pWnd == NULL)
        return NULL;

    return smart_cast<T*>(pWnd);
}

typedef luabind::class_<CUIDialogWndEx, WrapType, luabind::bases<CUIDialogWnd, DLL_Pure>> export_class;
