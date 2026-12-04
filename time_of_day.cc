#include "time_of_day.h"

#include <stdint.h>

#include <cassert>
#include <format>
#include <ostream>

namespace lab4 {
namespace {

constexpr int kMinutesPerDay = Time::kHoursPerDay * Time::kMinutesPerHour;

}  // namespace

Time::Time(int hours, int minutes)
    : hours_(static_cast<uint8_t>(hours)),
      minutes_(static_cast<uint8_t>(minutes)) {
  assert(hours >= 0 && hours < kHoursPerDay);
  assert(minutes >= 0 && minutes < kMinutesPerHour);
}

Time Time::AddMinutes(unsigned int minute_offset) const {
  const int current = hours() * kMinutesPerHour + minutes();
  const int offset = static_cast<int>(minute_offset % kMinutesPerDay);
  const int result = (current + offset) % kMinutesPerDay;
  return Time(result / kMinutesPerHour, result % kMinutesPerHour);
}

Time& Time::operator++() {
  *this = AddMinutes(1u);
  return *this;
}

Time Time::operator++(int) {
  const Time previous(*this);
  ++*this;
  return previous;
}

Time& Time::operator--() {
  *this = *this - 1u;
  return *this;
}

Time Time::operator--(int) {
  const Time previous(*this);
  --*this;
  return previous;
}

Time::operator short int() const { return static_cast<short int>(hours()); }

Time::operator bool() const { return hours() != 0 && minutes() != 0; }

Time operator+(const Time& time, unsigned int minutes) {
  return time.AddMinutes(minutes);
}

Time operator-(const Time& time, unsigned int minutes) {
  return time.AddMinutes(kMinutesPerDay - minutes % kMinutesPerDay);
}

std::ostream& operator<<(std::ostream& output, const Time& time) {
  return output << std::format("{:02}:{:02}", time.hours(), time.minutes());
}

}  // namespace lab4
