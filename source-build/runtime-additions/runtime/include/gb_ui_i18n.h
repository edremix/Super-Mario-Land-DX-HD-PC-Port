#pragma once
const char* gb_ui_text(const char* text);
const char* gb_ui_label(const char* text);
int gb_ui_language();
void gb_ui_set_language(int language);
#ifdef GB_HAS_SDL2
#include "imgui.h"
#include <vector>
#include <string>
namespace Ui {
using namespace ImGui;
inline const char* translated_arg(const char* s){return gb_ui_text(s);}
inline char* translated_arg(char* s){return s;}
template<class T> inline T translated_arg(T x){return x;}
inline void Text(const char* text){ImGui::TextUnformatted(gb_ui_text(text));}
inline void TextDisabled(const char* text){ImGui::TextDisabled("%s",gb_ui_text(text));}
inline void TextWrapped(const char* text){ImGui::TextWrapped("%s",gb_ui_text(text));}
inline void TextColored(const ImVec4& c,const char* text){ImGui::TextColored(c,"%s",gb_ui_text(text));}
template<class... A> inline void Text(const char* fmt,A... a){ImGui::Text(gb_ui_text(fmt),translated_arg(a)...);}
template<class... A> inline void TextDisabled(const char* fmt,A... a){ImGui::TextDisabled(gb_ui_text(fmt),translated_arg(a)...);}
template<class... A> inline void TextWrapped(const char* fmt,A... a){ImGui::TextWrapped(gb_ui_text(fmt),translated_arg(a)...);}
template<class... A> inline void TextColored(const ImVec4& color,const char* fmt,A... a){ImGui::TextColored(color,gb_ui_text(fmt),translated_arg(a)...);}
inline void TextUnformatted(const char* text,const char* end=nullptr){if(end)ImGui::TextUnformatted(text,end);else ImGui::TextUnformatted(gb_ui_text(text));}
inline bool Begin(const char* name,bool* open=nullptr,ImGuiWindowFlags flags=0){return ImGui::Begin(gb_ui_label(name),open,flags);}
inline bool BeginCombo(const char* label,const char* preview,ImGuiComboFlags flags=0){return ImGui::BeginCombo(gb_ui_label(label),gb_ui_text(preview),flags);}
inline ImVec2 CalcTextSize(const char* text,const char* end=nullptr,bool hide=false,float wrap=-1){return ImGui::CalcTextSize(end?text:gb_ui_text(text),end,hide,wrap);}
inline bool Combo(const char* label,int* current,const char* const items[],int count,int height=-1){std::vector<const char*> localized;for(int i=0;i<count;i++)localized.push_back(gb_ui_text(items[i]));return ImGui::Combo(gb_ui_label(label),current,localized.data(),count,height);}
inline bool Combo(const char* label,int* current,const char* items,int height=-1){std::vector<const char*> all;for(const char* p=items;*p;p+=std::char_traits<char>::length(p)+1)all.push_back(p);return Combo(label,current,all.data(),(int)all.size(),height);}
#define GB_UI_WRAP(method) template<class... A> inline auto method(const char* label,A... args)->decltype(ImGui::method(label,args...)){return ImGui::method(gb_ui_label(label),args...);}
GB_UI_WRAP(Button)
GB_UI_WRAP(SmallButton)
GB_UI_WRAP(Checkbox)
GB_UI_WRAP(CollapsingHeader)
GB_UI_WRAP(InputText)
GB_UI_WRAP(InputInt)
GB_UI_WRAP(SliderInt)
GB_UI_WRAP(SliderFloat)
GB_UI_WRAP(Selectable)
GB_UI_WRAP(TableSetupColumn)
GB_UI_WRAP(OpenPopup)
GB_UI_WRAP(BeginPopup)
#undef GB_UI_WRAP
}
#endif

