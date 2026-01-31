#pragma once
#include <vector>

template<typename T>
T getMinimum(const std::vector<T>& values)
{
    if(values.size() == 0)
        return T();

    T min = values[0];

    for(int i = 1; i < values.size(); i++)
    {
        if(values[i] < min)
        {
            min = values[0];
        }
    }

    return min;
}

template<typename T>
T getMaximum(const std::vector<T>& values)
{
    if(values.size() == 0)
        return T();

    T min = values[0];

    for(int i = 1; i < values.size(); i++)
    {
        if(values[i] < min)
        {
            min = values[0];
        }
    }

    return min;
}