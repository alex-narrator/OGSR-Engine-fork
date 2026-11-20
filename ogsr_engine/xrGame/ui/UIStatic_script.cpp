#include "stdafx.h"
#include "UIStatic.h"
#include "UILines.h"

using namespace luabind;


void CUIStatic::script_register(lua_State* L)
{
    module(L)[(class_<CUIStatic, CUIWindow>("CUIStatic")
                  .def(constructor<>())

                  .def("SetText", (void(CUIStatic::*)(LPCSTR))(&CUIStatic::SetText))
                  .def("SetTextST", (void(CUIStatic::*)(LPCSTR))(&CUIStatic::SetTextST))
                  .def("GetText", &CUIStatic::GetText)
                  .def("IsMultibyteFont", [](CUIStatic* self) -> bool { return self->m_pLines->GetFont()->IsMultibyte(); })

                  .def("SetTextX", &CUIStatic::SetTextX)
                  .def("SetTextY", &CUIStatic::SetTextY)
                  .def("GetTextX", &CUIStatic::GetTextX)
                  .def("GetTextY", &CUIStatic::GetTextY)

                  .def("SetColor", &CUIStatic::SetColor)
                  .def("GetColor", &CUIStatic::GetColor)
                  .def("SetColorA", [](CUIStatic* self, u8 alpha) { self->SetColor(subst_alpha(self->GetColor(), alpha)); })
                  .def("SetTextColor", &CUIStatic::SetTextColor_script)
                  .def("SetTextColor", (void(CUIStatic::*)(u32)) & CUIStatic::SetTextColor)
                  .def("GetTextColor", &CUIStatic::GetTextColor)
                  .def("SetLightAnim", &CUIStatic::SetClrLightAnim)
                  .def("ResetLightAnim", &CUIStatic::ResetClrAnimation)
                  .def("SetLightAnimDelay", &CUIStatic::SetClrAnimDelay)
                  .def("IsLightAnimStopped", &CUIStatic::IsClrAnimStoped)
                  .def("Init", (void(CUIStatic::*)(float, float, float, float)) & CUIStatic::Init)
                  .def("Init", (void(CUIStatic::*)(LPCSTR, float, float, float, float)) & CUIStatic::Init)
                  .def("InitTexture", &CUIStatic::InitTexture)
                  .def("InitTextureEx", &CUIStatic::InitTextureEx)
                  .def("SetTextureOffset", &CUIStatic::SetTextureOffset)

                  .def("GetOriginalRect", &CUIStatic::GetOriginalRect)
                  .def("SetOriginalRect", (void(CUIStatic::*)(float, float, float, float)) & CUIStatic::SetOriginalRect)
                  .def("ResetOriginalRect", &CUIStatic::ResetOriginalRect)
                  .def("SetNoShaderCache", &CUIStatic::SetNoShaderCache)
                  .def("SetStretchTexture", &CUIStatic::SetStretchTexture)
                  .def("GetStretchTexture", &CUIStatic::GetStretchTexture)
                  .def("GetTextureName", &CUIStatic::GetTextureName)

                  .def("SetTextAlign", &CUIStatic::SetTextAlign_script)
                  .def("GetTextAlign", &CUIStatic::GetTextAlign_script)

                  .def("SetHeading", &CUIStatic::SetHeading)
                  .def("GetHeading", &CUIStatic::GetHeading)
                  .def("EnableHeading", &CUIStatic::EnableHeading)
                  .def("HeadingEnabled", &CUIStatic::Heading)
                  .def("SetHeadingPivot", &CUIStatic::SetHeadingPivot)
                  .def("SetConstHeading", &CUIStatic::SetConstHeading)
                  .def("GetConstHeading", &CUIStatic::GetConstHeading)
                  .def("SetOriginalHeading", &CUIStatic::SetOriginalHeading)
                  .def("GetOriginalHeading", &CUIStatic::GetOriginalHeading)

                  .def("ClipperOn", &CUIStatic::ClipperOn)
                  .def("ClipperOff", (void(CUIStatic::*)(void)) & CUIStatic::ClipperOff)
                  .def("GetClipperState", &CUIStatic::GetClipperState)
                  .def("SetClipRect", &CUIStatic::SetClipRect)
                  .def("GetClipRect", &CUIStatic::GetClipperRect)

                  .def("SetTextComplexMode", &CUIStatic::SetTextComplexMode)
                  .def("AdjustWidthToText", &CUIStatic::AdjustWidthToText)
                  .def("AdjustHeightToText", &CUIStatic::AdjustHeightToText)
                  .def("SetVTextAlign", &CUIStatic::SetVTextAlignment)
                  .def("SetTextPos", &CUIStatic::SetTextPos)
        
                  .def("SetRounded", &CUIStatic::SetRounded)
                  .def("IsRounded", &CUIStatic::IsRounded)
                  .def("GetSegmentsCount", &CUIStatic::GetSegmentsCount)
                  .def("SetSegmentsCount", &CUIStatic::SetSegmentsCount)
    )];
}
