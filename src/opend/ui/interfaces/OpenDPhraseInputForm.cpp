#include "OpenDPhraseInputForm.h"

#include "../ghui/ghui.h"
#include "../OpenD.h"

void OpenDPhraseInputForm(OpenD *opend, bool &isFormOpen, char *InputBuf, size_t size)
{
    GHUI::SetNextFormSize({600.0f, 290.0f});
    GHUI::Begin("#PhraseInputForm", nullptr, GHUIFormFlags_NoTitleBar | GHUIFormFlags_AlwaysHorizontalScrollbar);

    if(!GHUI::IsFormFocused()) isFormOpen = false;

    auto phrases = opend->getOpenDMsgTable().getStandardPhrases();
    float width{0.0f};
    float widthCurrent{0.0f};

    for(auto &phrase : phrases) width += GHUI::CalcTextSize(phrase.c_str()).x + GHUI::GetStyle().ItemInnerSpacing.x * 2.0f + GHUI::GetStyle().ItemSpacing.x;

    int idCount = 0;
    for(auto &phrase : phrases)
    {
        GHUI::PushID(idCount++);
        if(GHUI::Button(phrase.c_str()))
        {
            snprintf(InputBuf + strlen(InputBuf), size - strlen(InputBuf), "%s", phrase.c_str());
            isFormOpen = false;
        }
        widthCurrent += GHUI::CalcTextSize(phrase.c_str()).x + GHUI::GetStyle().ItemInnerSpacing.x * 2.0f + GHUI::GetStyle().ItemSpacing.x;
        if(widthCurrent > width / 4.0f) widthCurrent = 0;
        else GHUI::SameLine();
        GHUI::PopID();
    }

    GHUI::End();
}