#ifndef LAB4_TIME_OF_DAY_H_
#define LAB4_TIME_OF_DAY_H_

#include <stdint.h>

#include <iosfwd>

namespace lab4 {

class Time {
 public:
  static constexpr int kHoursPerDay = 24;
  static constexpr int kMinutesPerHour = 60;

  Time() = default;
  Time(int hours, int minutes);
  Time(const Time&) = default;
  Time& operator=(const Time&) = default;

  int hours() const { return hours_; }
  int minutes() const { return minutes_; }

  Time AddMinutes(unsigned int minute_offset) const;

  Time& operator++();
  Time operator++(int);
  Time& operator--();
  Time operator--(int);

  explicit operator short int() const;
  operator bool() const;

 private:
  uint8_t hours_ = 0;
  uint8_t minutes_ = 0;
};

Time operator+(const Time& time, unsigned int minutes);
Time operator-(const Time& time, unsigned int minutes);
std::ostream& operator<<(std::ostream& output, const Time& time);

}  // namespace lab4

#endif  // LAB4_TIME_OF_DAY_H_
