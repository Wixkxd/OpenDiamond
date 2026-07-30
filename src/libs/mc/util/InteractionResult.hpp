#pragma once


namespace mc {

class InteractionResult {
public:
    // CHECK
    enum class EInteractionResult {
        CONSUME,
        CONSUME_PARTIAL,
        FAIL,
        PASS,
        SUCCESS
    };
};

}