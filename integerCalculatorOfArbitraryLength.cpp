/*************************
 * Автор: Захаров Никита *
 * Вариант: не требуется *
 *************************/

#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

// Объявление функций
string addNumbers(const string number1, const string number2);
string subtractNumbers(const string number1, const string number2);
int compareNumbers(const string number1, const string number2);
bool isGreater(const string number1, const string number2);
bool isEqual(const string number1, const string number2);
string inputNumber(const string &prompt);

int main() {
    
  string number1; 
  string number2;
  string sum;
  string difference;
  
  number1 = inputNumber("Введите первое число: ");
  number2 = inputNumber("Введите второе число: ");

  cout << "Первое число: " << number1 << endl
       << "Второе число: " << number2 << endl;

  // Сравнение чисел
  if (isGreater(number1, number2)) {
    cout << "Первое число больше второго" << endl;
  } else if (isEqual(number1, number2)) {
    cout << "Числа равны" << endl;
  } else {
    cout << "Второе число больше первого" << endl;
  }

  // Сложение чисел
  sum = addNumbers(number1, number2);
  cout << "Сумма: " << sum << endl;

  // Вычитание чисел
  difference = subtractNumbers(number1, number2);
  cout << "Разность (от первого числа отняли второе): " << difference << endl;

  return 0;
}

// Функция для ввода числа с проверкой
string inputNumber(const string &prompt) {
    
  string number;
  
  while (true) {
    cout << prompt;
    cin >> number;
    
    int minNumberSize = 1;

    // Удаляем ведущие нули
    while (number.size() > minNumberSize && number[0] == '0') {
      number.erase(number.begin());
    }

    // Проверяем, что число состоит только из цифр
    bool valid = true;
    for (char currentCharacterOfTheLine : number) {
      if (!isdigit(currentCharacterOfTheLine)) {
        valid = false;
        
        break;
      }
    }
    
    if (valid) {
      return number;
    } else {
      cout << "Некорректный ввод чисел! Попробуйте снова" << endl;
    }
  }
}

// Сравнение двух чисел
int compareNumbers(const string number1, const string number2) {
    
  if (number1.size() > number2.size()) return 1;
    
  if (number1.size() < number2.size()) return -1;
    
  for (size_t index = 0; index < number1.size(); ++index) {
    if (number1[index] > number2[index]) return 1;
        
    if (number1[index] < number2[index]) return -1;
  }
  
  return 0;
}

bool isGreater(const string number1, const string number2) {
    
  return compareNumbers(number1, number2) > 0;
}

bool isEqual(const string number1, const string number2) {
    
  return compareNumbers(number1, number2) == 0;
}

// Сложение двух больших чисел
string addNumbers(const string number1, const string number2) {
    
  string result;

  int lenOfNumber1 = number1.size();
  int lenOfNumber2 = number2.size();
  int maxLen = max(lenOfNumber1, lenOfNumber2);
  
  int digitOfNumber1; // Текущий разряд первого числа
  int digitOfNumber2; // Текущий разряд второго числа
  int carry = 0; // Хранит перенос после сложения предыдущих разрядов
  int sum; //Сумма текущих разрядов с переносом

  for (int index = 0; index < maxLen; ++index) {
    // Цифры из разрядов берем справа налево
    digitOfNumber1 = (index < lenOfNumber1) ? number1[lenOfNumber1 - 1 - index] - '0' : 0;
    digitOfNumber2 = (index < lenOfNumber2) ? number2[lenOfNumber2 - 1 - index] - '0' : 0;
    sum = digitOfNumber1 + digitOfNumber2 + carry;
    
    // Если sum больше 9, то перенос обновится до единицы для следующего
    // разряда новой итерации, если нет - сбросится до нуля
    carry = sum / 10;
    
    // В result добавляется последняя цифра суммы (sum % 10),
    // которая преобразуется обратно в символ (+ '0')
    result.push_back((sum % 10) + '0');
  }

  if (carry) {
    result.push_back(carry + '0');
  }

  reverse(result.begin(), result.end());
  
  return result;
}

// Вычитание (предполагается, что a >= b)
string subtractNumbers(const string number1, const string number2) {
    
  if (compareNumbers(number1, number2) < 0)
    return "Ошибка: отрицательный результат";

  string result;
  
  int lenOfNumber1 = number1.size();
  int lenOfNumber2 = number2.size();
  
  int digitOfNumber1; // Текущий разряд первого числа
  int digitOfNumber2; // Текущий разряд второго числа
  int borrow = 0; // Хранит 0 или 1 для заема со следующего разряда отнимаемого числа
  // Временная переменная для хранения результата
  // вычитания текущих разрядов с учетом заема
  int sub;

  for (int index = 0; index < lenOfNumber1; ++index) {
    // Цифры из разрядов берем справа налево
    digitOfNumber1 = number1[lenOfNumber1 - 1 - index] - '0';
    digitOfNumber2 = (index < lenOfNumber2) ? number2[lenOfNumber2 - 1 - index] - '0' : 0;
    sub = digitOfNumber1 - digitOfNumber2 - borrow;
    
    // Если sub отрицательный, прибавляем 10,
    // так как заем берется из следующего разряда
    if (sub < 0) {
      sub += 10;
      borrow = 1;
    } else {
      borrow = 0;
    }
    
    result.push_back(sub + '0');
  }

  int minNumberSize = 1;
  
  // Удаляем ведущие нули
  while (result.size() > minNumberSize && result.back() == '0') {
    result.pop_back();
  }

  reverse(result.begin(), result.end());
  
  return result;
}