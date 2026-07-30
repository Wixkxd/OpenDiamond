#pragma once

typedef void *AIL_enqueue_event;

inline AIL_enqueue_event AIL_enqueue_event_start()
{
    return ((AIL_enqueue_event(*)()) 0x034C14D8)();
}

inline AIL_enqueue_event *AIL_enqueue_event_buffer(AIL_enqueue_event event, void *buffer, size_t size, int unk = 0)
{
    return ((AIL_enqueue_event * (*) (AIL_enqueue_event, void *, size_t, int) ) 0x034C1708)(event, buffer, size, unk);
}

inline void AIL_enqueue_event_end_named(AIL_enqueue_event event, const char *eventName)
{
    ((void (*)(AIL_enqueue_event, const char *)) 0x034C1E10)(event, eventName);
}