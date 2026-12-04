#include <charconv>
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>

#include "time_of_day.h"

namespace {

using lab4::Time;

std::optional<unsigned int> ReadNumber(std::string_view prompt,
                                       unsigned int max) {
  constexpr std::string_view kWhitespace = " \t\r\n\v\f";
  std::string line;
  while (true) {
    std::cout << prompt << " (0–" << max << "): ";
    if (!std::getline(std::cin, line)) {
      std::cout << "\nВвод завершён.\n";
      return std::nullopt;
    }

    const auto first = line.find_first_not_of(kWhitespace);
    if (first != std::string::npos) {
      const auto last = line.find_last_not_of(kWhitespace);
      const char* const end = line.data() + last + 1;
      unsigned int value = 0;
      const auto [ptr, error] =
          std::from_chars(line.data() + first, end, value);
      if (error == std::errc{} && ptr == end && value <= max) {
        return value;
      }
    }
    std::cout << "Ошибка. Введите одно целое число от 0 до " << max << ".\n";
  }
}

void ShowOperators(const Time& time, unsigned int offset) {
  Time incremented(time);
  Time decremented(time);
  Time post_incremented(time);
  Time post_decremented(time);
  const Time before_increment = post_incremented++;
  const Time before_decrement = post_decremented--;
  const bool both_nonzero = time;

  std::cout << "\nЗадание 2. Перегрузка операторов\n"
            << "++t: " << ++incremented << '\n'
            << "--t: " << --decremented << '\n'
            << "t++: вернулось " << before_increment << ", стало "
            << post_incremented << '\n'
            << "t--: вернулось " << before_decrement << ", стало "
            << post_decremented << '\n'
            << "static_cast<short int>(t): " << static_cast<short int>(time)
            << '\n'
            << "Преобразование в bool: " << (both_nonzero ? "true" : "false")
            << '\n'
            << "t + " << offset << " мин: " << (time + offset) << '\n'
            << "t - " << offset << " мин: " << (time - offset) << '\n';
}

}  // namespace

int main() {
  std::cout << "Лабораторная работа №4. Вариант 1\n";
  const auto hours = ReadNumber("Часы", Time::kHoursPerDay - 1);
  if (!hours) {
    return 0;
  }
  const auto minutes = ReadNumber("Минуты", Time::kMinutesPerHour - 1);
  if (!minutes) {
    return 0;
  }
  const auto offset =
      ReadNumber("Сдвиг в минутах", std::numeric_limits<unsigned int>::max());
  if (!offset) {
    return 0;
  }

  const Time midnight;
  const Time time(static_cast<int>(*hours), static_cast<int>(*minutes));
  const Time copy(time);
  std::cout << "\nЗадание 1. Класс Time\n"
            << "Конструктор по умолчанию: " << midnight << '\n'
            << "Конструктор с параметрами: " << time << '\n'
            << "Конструктор копирования: " << copy << '\n'
            << "Значения полей: часы = " << time.hours()
            << ", минуты = " << time.minutes() << '\n'
            << "AddMinutes(" << *offset << "): " << time.AddMinutes(*offset)
            << '\n'
            << "Исходное время: " << time << '\n';

  ShowOperators(time, *offset);
}
