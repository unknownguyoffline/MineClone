#include "Events.hpp"

void EventDispatcher::AddListener(EventListener& listener)
{
	mListeners.push_back(&listener);
}

void EventDispatcher::Dispatch(uint32_t eventCode, void* data)
{
	for (int i = 0; i < mListeners.size(); i++)
	{
		mListeners[i]->Invoke(eventCode, data);
	}
}

void EventListener::Invoke(uint32_t eventCode, void* eventData)
{
	mCallback(eventCode, eventData);
}