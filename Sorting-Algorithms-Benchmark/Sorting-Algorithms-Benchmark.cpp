#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <string>
#include <algorithm>
#include <random>

using namespace std;

struct Cell1 {
	int iter = 0;
	int compar = 0;
	int swap = 0;
	double time = 0;
};


Cell1 SortStraightInsertion(vector<int> arr) {
	Cell1 res;
	auto start = std::chrono::high_resolution_clock::now();

	for (int i = 1; i < arr.size(); i++) {
		int key = arr[i];
		res.iter++;
		int j = i - 1;
		while (j >= 0 && arr[j] > key) {
			res.compar++;
			res.iter++;
			arr[j + 1] = arr[j];
			res.swap++;
			j--;
		}
		arr[j + 1] = key;
		res.swap++;
	}


	auto end = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration<double, std::milli>(end - start);
	double ms = duration.count();
	res.time = ms;
	return res;
}

Cell1 SortSipmleSelect(vector<int> arr) {
	Cell1 res;
	auto start = std::chrono::high_resolution_clock::now();
	for (int i = 0; i < arr.size(); i++) {
		int minPosition = i;
		res.iter++;
		for (int j = i + 1; j < arr.size(); j++) {
			res.iter++;
			if (arr[minPosition] > arr[j]) {
				minPosition = j;
				res.compar++;
			}
		}
		res.swap++;
		swap(arr[minPosition], arr[i]);

	}
	auto end = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration<double, std::milli>(end - start);
	double ms = duration.count();
	res.time = ms;
	return res;
}

Cell1 SortBuble(vector<int> arr) {
	Cell1 result;
	auto start = std::chrono::high_resolution_clock::now();
	for (int i = 0; i < arr.size() - 1; i++) {
		result.iter++;
		for (int j = 0; j < arr.size() - 1 - i; j++) {
			result.iter++;
			result.compar++;
			if (arr[j + 1] < arr[j]) {

				swap(arr[j], arr[j + 1]);
				result.swap++;
			}
		}
	}

	auto end = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration<double, std::milli>(end - start);
	double ms = duration.count();
	result.time = ms;
	return result;
}

Cell1 SortQuick(vector<int> arr) {
	Cell1 result;

	auto start = std::chrono::high_resolution_clock::now();

	vector<pair<int, int>> stack;
	stack.push_back({ 0, (int)arr.size() - 1 });

	while (!stack.empty()) {
		int l = stack.back().first;
		int r = stack.back().second;
		stack.pop_back();

		int i = l;
		int j = r;
		int pivot = arr[(l + r) / 2];
		result.iter++;

		while (i <= j) {
			while (arr[i] < pivot) { i++; result.compar++; }
			while (arr[j] > pivot) { j--; result.compar++; }
			if (i <= j) {
				swap(arr[i], arr[j]);
				result.swap++;
				i++; j--;
			}
		}


		if (l < j) stack.push_back({ l, j });
		if (i < r) stack.push_back({ i, r });


	}

	auto end = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration<double, std::milli>(end - start);
	double ms = duration.count();
	result.time = ms;
	return result;

}

vector<int> PartiallySorted(vector<int> arr, int percentSorted) {


	int border = arr.size() * percentSorted / 100;

	random_device rd;
	mt19937 g(rd());

	shuffle(arr.begin() + border, arr.end(), g);

	return arr;
}

vector<vector<Cell1>> Task1(vector<int> arr20, vector<int> arr500, vector<int> arr1000, vector<int> arr3000, vector<int> arr5000, vector<int> arr10000) {
	vector<vector<Cell1>> table(6, vector<Cell1>(4));
	const char* columnNames[] = { "SortStraightInsertion", "SortSipmleSelect", "SortBuble", "SortQuick" };
	const char* rowNames[] = { "20", "500", "1000", "3000", "5000", "10000" };
	vector<vector<int>> arrays = { arr20, arr500, arr1000, arr3000, arr5000, arr10000 };

	for (int i = 0; i < 6; i++) {
		table[i][0] = SortStraightInsertion(arrays[i]);
		table[i][1] = SortSipmleSelect(arrays[i]);
		table[i][2] = SortBuble(arrays[i]);
		table[i][3] = SortQuick(arrays[i]);
	}

	cout << setw(10) << "Size";
	for (int i = 0; i < 4; i++) {
		cout << setw(45) << columnNames[i];
	}
	cout << endl;

	for (int i = 0; i < 6; i++) {
		cout << setw(10) << rowNames[i];
		for (int j = 0; j < 4; j++) {
			cout << setw(45) << ("I:" + to_string(table[i][j].iter) +
				" C:" + to_string(table[i][j].compar) +
				" S:" + to_string(table[i][j].swap) +
				" T:" + to_string(table[i][j].time));
		}
		cout << endl;
	}
	return table;
}

vector<vector<Cell1>> Task2(vector<int> arr) {
	vector<vector<Cell1>> table(7, vector<Cell1>(4));
	const char* columnNames[] = { "SortStraightInsertion", "SortSipmleSelect", "SortBuble", "SortQuick" };
	const char* rowNames[] = { "Random", "Sorted", "Reversed","25%", "50%", "75%" };

	vector<int> arr1 = arr;
	sort(arr1.begin(), arr1.end());

	vector<int> arr2 = arr;
	sort(arr.begin(), arr.end(), greater<int>());

	vector<vector<int>> arrays = { arr, arr1, arr2, PartiallySorted(arr,25), PartiallySorted(arr,50),PartiallySorted(arr,75) };
	for (int i = 0; i < 6; i++) {
		table[i][0] = SortStraightInsertion(arrays[i]);
		table[i][1] = SortSipmleSelect(arrays[i]);
		table[i][2] = SortBuble(arrays[i]);
		table[i][3] = SortQuick(arrays[i]);
	}

	cout << setw(10) << "pupupu";
	for (int i = 0; i < 4; i++) {
		cout << setw(45) << columnNames[i];
	}
	cout << endl;

	for (int i = 0; i < 6; i++) {
		cout << setw(10) << rowNames[i];
		for (int j = 0; j < 4; j++) {
			cout << setw(45) << ("I:" + to_string(table[i][j].iter) +
				" C:" + to_string(table[i][j].compar) +
				" S:" + to_string(table[i][j].swap) +
				" T:" + to_string(table[i][j].time));
		}
		cout << endl;
	}
	return table;
}

void Task3(vector<vector<Cell1>> table) {
	const char* names[] = { "Insertion", "Select", "Bubble", "Quick" };

	double avg[4] = { 0 };


	for (int j = 0; j < 4; j++) {
		for (int i = 0; i < 6; i++) {
			avg[j] += table[i][j].time;
		}
		avg[j] /= 6;
	}


	int best = 0;
	for (int j = 1; j < 4; j++) {
		if (avg[j] < avg[best]) {
			best = j;
		}
	}

	cout << "\nСреднее время выполнения:\n";
	for (int j = 0; j < 4; j++) {
		cout << names[j] << ": " << avg[j] << " ms\n";
	}

	cout << "\nСамый быстрый алгоритм: " << names[best] << "\n\n";

	if (names[best] == "Quick") {
		cout << "Вывод:\n";
		cout << "Быстрее всего оказался алгоритм QuickSort, так как его средняя сложность O(n log n).\n";
		cout << "Алгоритмы Insertion, Selection и Bubble имеют сложность O(n^2),\n";
		cout << "поэтому при увеличении размера массива они работают значительно медленнее.\n";
	}
	if (names[best] == "Insertion") {
		cout << "На частично отсортированных массивах Insertion Sort оказался самым быстрым\n";
		cout << "так как он эффективно использует уже отсортированную часть массива.\n";
		cout << "Количество сдвигов минимально, и алгоритм работает почти за O(n) при высокой степени сортированности.\n";
		cout << "Другие алгоритмы(Selection, Bubble, QuickSort) не используют информацию о частичной упорядоченности,\n";
		cout << "поэтому их время работы существенно больше.\n";
	}
}

void Task4(vector<int>& arr) {

	for (int i = 0; i < arr.size(); i++) {
		arr[i] = (arr[i] / 10) * (arr[i] % 10);
	}
	for (int i = 0; i < arr.size(); i++) {
		int minPosition = i;
		int tmp;

		for (int j = i + 1; j < arr.size(); j++) {

			if (arr[minPosition] < arr[j]) {
				minPosition = j;

			}
		}

		tmp = arr[minPosition];
		arr[minPosition] = arr[i];
		arr[i] = tmp;

	}
	for (int i = 0; i < arr.size(); i++) {
		cout << arr[i] << endl;
	}

}

vector<int> generateArray(int size) {
	vector<int> arr(size);
	for (int i = 0; i < size; i++) {
		arr[i] = rand() % 10000;
	}
	return arr;
}

int inputarr() {
	string input;
	int size;
	while (true) {
		cout << "Введите размер массива (целое число > 0): ";
		cin >> input;


		bool isNumber = true;
		for (char c : input) {
			if (!isdigit(c)) {
				isNumber = false;
				break;
			}
		}

		if (!isNumber) {
			cout << "Ошибка! Введите целое положительное число.\n";
			continue;
		}

		size = stoi(input);

		if (size <= 0) {
			cout << "Размер массива должен быть больше 0.\n";
			continue;
		}

		break;
	}

	return size;
}

int main() {
	setlocale(LC_ALL, "Rus");
	srand(time(0));


	vector<int> arr20 = generateArray(20);
	vector<int> arr500 = generateArray(500);
	vector<int> arr1000 = generateArray(1000);
	vector<int> arr3000 = generateArray(3000);
	vector<int> arr5000 = generateArray(5000);
	vector<int> arr10000 = generateArray(10000);


	vector<vector<Cell1>> table;


	vector<vector<Cell1>> table1;
	vector<int> arrRandom;
	int N = 0;

	string input;
	int choice;

	while (true) {
		cout << "\nВыберите вариант:\n";
		cout << "1 - Исследование зависимости от размера массива\n";
		cout << "2 - Исследование влияния начальной упорядоченности\n";
		cout << "3 - Сделать выводы о том, какой алгоритм оказался самым быстрым\n";
		cout << "4 - Задание по варианту\n";
		cout << "0 - Выход\n";

		cout << "Ваш выбор: ";
		cin >> input;


		bool isNumber = true;
		for (char c : input) {
			if (!isdigit(c)) {
				isNumber = false;
				break;
			}
		}
		if (!isNumber) {
			cout << "Ошибка! Введите целое число (0-4).\n";
			continue;
		}

		choice = stoi(input);

		if (choice < 0 || choice > 4) {
			cout << "Введите только 0,1,2,3 или 4.\n";
			continue;
		}

		if (choice == 0) {

			break;
		}

		switch (choice) {
		case 1: {

			table = Task1(arr20, arr500, arr1000, arr3000, arr5000, arr10000);
			break;
		}
		case 2: {


			N = inputarr();
			arrRandom.resize(N);
			for (int i = 0; i < N; i++) arrRandom[i] = rand() % 10000;

			table1 = Task2(arrRandom);
			break;
		}
		case 3: {




			if (!table.empty()) Task3(table);
			if (!table1.empty()) Task3(table1);
			break;
		}
		case 4: {


			if (N == 0) N = inputarr();
			vector<int> arrRandom2(N);
			for (int i = 0; i < N; i++) arrRandom2[i] = rand() % 90 + 10;
			Task4(arrRandom2);
			break;
		}
		}
	}

	return 0;
}
