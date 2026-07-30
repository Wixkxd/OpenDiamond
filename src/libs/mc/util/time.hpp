#pragma once
#ifndef _LIBRARY_TIME_H_
#define _LIBRARY_TIME_H_

#include <cstdint>
#include <mc/internal/std/string.hpp>

#define TIMER_FREQUENCY 0x0ED1B768
#define TIMER_FREQUENCY_SECOND (TIMER_FREQUENCY / 4)

inline unsigned long long int getCurrentTime() {
	volatile unsigned int hightemp = 0, 
	high = 0, 
	low = 0;
	asm volatile(
	"mftbu %[hightemp] \n"
	"mftb %[low] \n"
	"mftbu %[high] \n"
	"cmplw %[hightemp], %[high] \n"
	"bne -0x10 \n"
	: [hightemp] "+r" (hightemp), [high] "+r" (high), [low] "+r" (low)
	:
	:);
	return ((unsigned long long int)high) << 32 | low;
}

class Timer {
public:
	inline Timer() : startTime(0),
	stopTime(0) {
		
	}
	
	inline Timer &init() {
		startTime = 0;
		stopTime = 0;
		return *this;
	}

	inline void Start() {
		this->startTime = getCurrentTime();
	}
	
	inline void Stop() {
		this->stopTime = getCurrentTime();
	}
	
	inline void Resume() {
		this->stopTime = 0;
	}
	
	inline void Reset() {
		this->startTime = 0;
		this->stopTime = 0;
	}
	
	inline bool elapsed(unsigned long long int time) {
		return getElapsedTime() > time; 
	}

	inline unsigned long long int getElapsedTime() {
		if (this->startTime == 0) {
			return 0;
		}
		if (this->stopTime == 0) {
			return getCurrentTime() - this->startTime;
		}
		return this->stopTime - this->startTime;
	}
	
private:
	unsigned long long int startTime;
	unsigned long long int stopTime;
};

#endif //_LIBRARY_TIME_H_