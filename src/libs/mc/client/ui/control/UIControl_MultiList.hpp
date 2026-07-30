#ifndef __UI_CONTROL_MULTILIST_H__
#define __UI_CONTROL_MULTILIST_H__

namespace net_link {
    static const unsigned int AddNewLabel__19UIControl_MultiListFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wi = 0x02E67C40;
    static const unsigned int AddNewCheckbox__19UIControl_MultiListFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wib = 0x02E67CA8;
}

class UIControl_MultiList {
public:
    void AddNewLabel(const mstd::wstring &wcstr, int unk_i0) {
        return ((void(*)(UIControl_MultiList*, const mstd::wstring&, int))net_link::AddNewLabel__19UIControl_MultiListFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wi)
        (this, wcstr, unk_i0);
    }

    void AddNewCheckbox(const mstd::wstring &wcstr, int unk_i0, bool unk_b0) {
        return ((void(*)(UIControl_MultiList*, const mstd::wstring&, int, bool))net_link::AddNewCheckbox__19UIControl_MultiListFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wib)
        (this, wcstr, unk_i0, unk_b0);
    }
};

#endif