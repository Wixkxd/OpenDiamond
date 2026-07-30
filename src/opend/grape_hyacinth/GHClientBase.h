#pragma once

class GHClientBase
{
public:
    GHClientBase() = default;
    virtual ~GHClientBase() = default;
    virtual void uiInit() = 0;
    virtual void update() = 0;
    virtual void draw() = 0;
};