#pragma once

#include "UIDialogWnd.h"

class CUIPdaWnd : public CUIDialogWnd
{
private:
    typedef CUIDialogWnd inherited;

protected:
    bool m_mForceRenderUI{};

public:
    CUIPdaWnd();
    virtual ~CUIPdaWnd() {};

    virtual void Init();

    virtual void Draw();
    virtual void Show();
    virtual void Hide();
    virtual bool OnMouse(float x, float y, EUIMessages mouse_action) override;
    void MouseMovement(float x, float y);
    virtual bool OnKeyboard(int dik, EUIMessages keyboard_action) override;

    virtual bool StopAnyMove() { return false; }

    Fvector2 last_cursor_pos{};
    bool bButtonL{}, bButtonR{};
    Fvector target_joystickrot{}, joystickrot{};
    float target_buttonpress{}, buttonpress{};

    void ResetJoystick(bool bForce)
    {
        if (bForce)
        {
            joystickrot.set(0.f, 0.f, 0.f);
            buttonpress = 0.f;
        }

        target_joystickrot.set(0.f, 0.f, 0.f);
        target_buttonpress = 0.f;
    }

    void SetForceRenderUI(bool val) { m_mForceRenderUI = val; };
    bool IsForceRenderUI() const { return m_mForceRenderUI; };
};
