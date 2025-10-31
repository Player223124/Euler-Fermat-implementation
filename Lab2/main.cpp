#include <iostream>
#include <cmath>
using namespace std;

// Функция, определяющая принадлежность числа к множеству простых
bool is_prime(int number) {
	if (number <= 1)
		return false;

	for (int i = 2; i * i <= number; i++) {
		if (number % i == 0)
			return false;
	}

	return true;
}

// Функция, вычисляющая НОД двух чисел 
int find_GCD(int a, int b) {
	while (b != 0) {
		int temp = b;
		b = a % b;
		a = temp;
	}
	return a;
}

// Функция Эйлера
int func_euler(int n) {
	int result = n;
	for (int p = 2; p * p <= n; ++p) {
		if (n % p == 0) {
			while (n % p == 0)
				n /= p;
			result -= result / p;
		}
	}
	if (n > 1)
		result -= result / n;
	return result;
}


int main() {
	// Настройки компилятора
	setlocale(LC_ALL, "RUS");

	// Ввод данных
	//int a = 317, deg = 273, b = 39; // Эйлер
	int a = 19, deg = 67, b = 12; 
	//int a = 267, deg = 311, b = 37; // Ферма

	// Определение метода решения
	if (is_prime(b)) { // Малая теорема Ферма
		// Поиск НОД
		if (find_GCD(a, b) == 1) { // НОД равен единице
			cout << b << " - простое число\nНОД( (" << a << ")^" << deg << ", " << b << ") = 1\nИспользуем малую теорему Ферма." << endl;
			int eq_deg = b - 1;
			cout << "(" << a << ")^" << eq_deg << " === 1 (mod " << b << ")" << endl;
			cout << "(" << a << ")^" << deg << " = " << "((" << a << ")^" << eq_deg << ")^" << deg / eq_deg << " * (" << a << ")^" << deg % eq_deg << endl;
			deg %= eq_deg;
			cout << "Ответ: (" << a << ")^" << deg << " = ";
			a %= b;
			cout << fmod(pow(a, deg), b)  << " (mod " << b << ")" << endl;
		}
		else cout << "НОД не равен единице" << endl;
	}
	else { // Теорема Эйлера
		if (find_GCD(a, b) == 1) { // НОД равен единице
			cout << b << " - не простое число\nНОД((" << a << ")^" << deg << ", " << b << ") = 1\nИспользуем теорему Эйлера." << endl;
			int eq_deg = func_euler(b);
			cout << "(" << a << ")^" << eq_deg << " === 1 (mod " << b << ")" << endl;
			cout << "(" << a << ")^" << deg << " = " << "((" << a << ")^" << eq_deg << ")^" << deg / eq_deg << " * (" << a << ")^" << deg % eq_deg << endl;
			deg %= eq_deg;
			cout << "Ответ: (" << a << ")^" << deg << " = ";
			a %= b;
			cout << fmod(pow(a, deg),b) << " (mod " << b << ")" << endl;
		}
		else cout << "НОД не равен единице" << endl;
	}
}