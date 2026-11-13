// UIMainIngameWnd.h:  окошки-информация в игре
//
//////////////////////////////////////////////////////////////////////

#pragma once

#include "UIGameLog.h"

#include "../alife_space.h"

#include "../script_export_space.h"

class CUIMainIngameWnd : public CUIWindow
{
public:
    CUIMainIngameWnd() {};
    virtual ~CUIMainIngameWnd() {};

    virtual void Init();

    bool OnKeyboardPress(int dik);

    void OnConnected() {};
    void reset_ui() {};

    DECLARE_SCRIPT_REGISTER_FUNCTION
};

add_to_type_list(CUIMainIngameWnd)
#undef script_type_list
#define script_type_list save_type_list(CUIMainIngameWnd)
