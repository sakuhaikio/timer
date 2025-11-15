#ifndef TIMER_H
#define TIMER_H

#include <concepts>
#include <chrono>

namespace timer {

#define TIME_TYPE_LIST \
    X(nanoseconds, nanoseconds) \
    X(microseconds, nanoseconds, microseconds) \
    X(milliseconds, nanoseconds, microseconds, milliseconds) \
    X(seconds, nanoseconds, microseconds, milliseconds, seconds)

#define X(name, ...) \
struct s_##name { float name = 0; \
protected: void set(double t) { name = t; } }; \
using name = s_##name;
TIME_TYPE_LIST
#undef X

template<typename T>
concept timescale =
#define X(name, ...) std::same_as<T, name> ||
    TIME_TYPE_LIST false;
#undef X

template<timescale... Args>
class time : public Args...
{
public:
    time(double t) { set(t); };
private:
    void set(double t);

    template<timescale unit, timescale... rArgs>
    void recursive_set(double t);
};

template <timescale... Args>
inline void time<Args...>::set(double t)
{
     recursive_set<Args...>(t); 
}

template<timescale... Args>
template<timescale unit, timescale... rArgs>
inline void time<Args...>::recursive_set(double t)
{
    unit::set(t);
    if constexpr (sizeof... (rArgs))
        recursive_set<rArgs...>(t / 1e3);
}

template<timescale T>
struct type;

#define X(unit, ...) \
template <> struct type<unit> { using s_type = time<__VA_ARGS__>; };
TIME_TYPE_LIST
#undef X

template<timescale T>
class watch
{
    using Time = typename type<T>::s_type;
public:
    watch() = default;
    void start();
    void stop();
    Time time = Time(0);
private:
    std::chrono::time_point<std::chrono::high_resolution_clock> start_time;
};

template<timescale T>
inline void watch<T>::start()
{
    start_time = std::chrono::high_resolution_clock::now();
}

template<timescale T>
inline void watch<T>::stop()
{
    auto stop = std::chrono::high_resolution_clock::now();
    time = Time( std::chrono::duration_cast<std::chrono::nanoseconds>(stop - start_time).count());
}

}

#endif
