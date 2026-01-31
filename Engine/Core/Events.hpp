#pragma once
#include <functional>
#include  <stdint.h>

#define SET_METHOD_CALLBACK(function) std::bind(&function, this, std::placeholders::_1, std::placeholders::_2)

class EventListener
{
public:
	void Invoke(uint32_t eventCode, void* eventData);
	EventListener(std::function<void(uint32_t eventCode, void* eventData)> callback) : mCallback(callback) {}
private:
	std::function<void(uint32_t eventCode, void* eventData)> mCallback;
};

class EventDispatcher
{
public:
	void AddListener(EventListener& listener);
	void Dispatch(uint32_t eventCode, void* data);

private:
	std::vector<EventListener*> mListeners;
};