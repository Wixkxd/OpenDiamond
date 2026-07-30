#pragma once

namespace mc_nn::swkbd{

bool IsDecideOkButton(bool *outIsSelected){
    return ((bool(*)(bool*))0x0380778C)(outIsSelected);
}

bool IsDecideCancelButton(bool *outIsSelected){
    return ((bool(*)(bool*))0x0380777C)(outIsSelected);
}

bool DisappearInputForm(){
    return ((bool(*)())0x0380775C)();
}

}