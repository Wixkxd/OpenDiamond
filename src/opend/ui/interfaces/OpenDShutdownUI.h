#pragma once

class OpenD;

class OpenDShutdownUI
{
    OpenD *opend;
    bool isShowUI{false};

public:
    OpenDShutdownUI(OpenD *opend);
    ~OpenDShutdownUI();

    inline void ShowUI(){ isShowUI = true; };
    void Update();
};