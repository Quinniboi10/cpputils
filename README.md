# C++ Utils
> Functions and classes are contained in the cpputils namespace

## assert.h
> Requires C++23*

Usage: `traced_assert(condition);`

Custom traced_assert that outputs stack trace along with file and line number. Automatically optimized away when NDEBUG is defined. Since `traced_assert` is a macro, it is not in the cpputils namespace.

*This header is automatically included in multiple places. To fall back to assert() from \<cassert\>, define CPPUTILS_USE_CASSERT

## numbers.h
> Requires C++11

Defines signed and unsigned fixed width integers, similar to how rust defines types.  
```
Unsigned types u8, u16, u32, u64, u128, usize
Signed types   i8, i16, i32, i64
```

## stopwatch.h
> Requires C++11

**std::string format_time(u64 milliseconds)**  
Takes a number of milliseconds and formats it into a human-readable string

Example: `1h 41m 0s` or `104ms`


**Stopwatch\<Precision\>**  
Class for timing events and arbitrary precisions
```cpp
Stopwatch<Precision>(); // Type, std::chrono::milliseconds for example
// Starts counting automatically upon construction

void start(); // Unpause, reset time to 0, and start counting
void reset(); // Alias for start
u64 elapsed(); // Returns elapsed time using whatever units were passed as the template parameter
void pause(); // Pauses the stopwatch
void resume(); // Unpauses the stopwatch
```

## ema.h
> Requires C++11

**ExpMovingAvg**  
Class for keeping exponential moving averages
```cpp
ExpMovingAvg(int smoothing factor = 30);

void step(int value); // Steps the EMA with the given value
double get(); // Returns the current EMA
```

## progbar.h
> Requires C++11  
> Expects fmt at ../external/fmt/fmt/format.h*

**ProgressBar**  
Class for keeping exponential moving averages
```cpp
ProgressBar();

std::string report(int value); // Steps the EMA with the given value
double get(); // Returns the current EMA
```

*For reference, see this repo. To include from another library, manually include fmt before using any fmt dependent library.