#include <iostream>
#include <random>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <string>
#include <iomanip>

const int N = 100;

// =========================
// Этап 2: Генерация и вывод
// =========================

void generate_array(int arr[]) {
	// Использование std::mt19937
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<>distrib(-99, 99);

	for (int i = 0; i < N; i++) {
		arr[i] = distrib(gen);
	}
}


void copy_array(const int src[], int dest[]) {
	// Ручное копирование массива
	for (int i = 0; i < N; i++) {
		dest[i] = src[i];
	}
}


void print_array(const int arr[]) {
	std::cout << "--------------------------------------------------\n";
	for (int i = 0; i < N; i++) {
		std::cout << std::setw(4) << arr[i] << " ";
		if ((i + 1) % 10 == 0) {
			std::cout << "\n";
		}
	}
	std::cout << "--------------------------------------------------\n";
}

// ==================
// Этап 3: Сортировки
// ==================

void bubble_sort(int arr[], int size) {
	bool swapped;
	for (int i = 0; i < size - 1; i++)
	{
		swapped = false;
		for (int j = 0; j < size - i - 1; j++) {
			if (arr[j] > arr[j + 1]) {
				std::swap(arr[j], arr[j + 1]);
				swapped = true;
			}
		}
		if (!swapped) break;
	}
}


void insertion_sort(int arr[], int size) {
	for (int i = 1; i < size; i++) {
		int key = arr[i];
		int j = i - 1;
		while (j >= 0 && arr[j] > key)
		{
			arr[j + 1] = arr[j];
			j--;
		}
		arr[j + 1] = key;
	}
}


void selection_sort(int arr[], int size) {
	for (int i = 0; i < size - 1; i++) {
		int min_idx = i;
		for (int j = i + 1; j < size; j++) {
			if (arr[j] < arr[min_idx]) {
				min_idx = j;
			}
		}
		std::swap(arr[i], arr[min_idx]);
	}
}


void shaker_sort(int arr[], int size) {
	int left = 0, right = size - 1;
	bool swapped = true;
	while (left < right && swapped) {
		swapped = false;
		for (int i = left; i < right; i++) {
			if (arr[i] > arr[i + 1]) {
				std::swap(arr[i], arr[i + 1]);
				swapped = true;
			}
		}
		right--;
		for (int i = right; i > left; i--) {
			if (arr[i] < arr[i - 1]) {
				std::swap(arr[i], arr[i - 1]);
				swapped = true;
			}
		}
		left++;
	}
}


void quick_sort_rec(int arr[], int low, int high) {
	if (low < high) {
		int pivot = arr[high];
		int i = (low - 1);
		for (int j = low; j <= high - 1; j++) {
			if (arr[j] < pivot) {
				i++;
				std::swap(arr[i], arr[j]);
			}
		}
		std::swap(arr[i + 1], arr[high]);
		int pi = i + 1;
		quick_sort_rec(arr, low, pi - 1);
		quick_sort_rec(arr, pi + 1, high);
	}
}


void quick_sort(int arr[], int size) {
	quick_sort_rec(arr, 0, size - 1);
}

// ======================
// Этап 4, 5, 6, 7: Поиск
// ======================


void find_min_max_unsorted(const int arr[], int size) {
	auto start = std::chrono::steady_clock::now();

	int min_val = arr[0], max_val = arr[0];
	for (int i = 1; i < size; i++) {
		if (arr[i] < min_val) min_val = arr[i];
		if (arr[i] > max_val) max_val = arr[i];
	}

	auto end = std::chrono::steady_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

	std::cout << "Min: " << min_val << ", Max: " << max_val << "\n";
	std::cout << "Search time (unsorted): " << duration << " ns\n";

	int avg = static_cast<int>(std::round((min_val + max_val) / 2.0));
	std::cout << "Average (rounded): " << avg << "\n";

	int count = 0;
	std::cout << "Coincidence indices: ";
	for (int i = 0; i < size; i++) {
		if (arr[i] == avg) {
			std::cout << i << " ";
			count++;
		}
	}
	std::cout << "Coincidence count: " << count << "\n";
}


void count_less_greater(const int arr[], int size, int a, int b) {
	// Линейный подсчет
	auto start = std::chrono::steady_clock::now();
	int less_a = 0, greater_b = 0;
	for (int i = 0; i < size; i++) {
		if (arr[i] < a) less_a++;
		if (arr[i] > b) greater_b++;
	}
	auto end = std::chrono::steady_clock::now();
	auto lin_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

	std::cout << "Linear:< " << a << ": " << less_a << "; >" << b << ": " << greater_b << "\n";
	std::cout << "Time: " << lin_time << " ns\n";

	// Бинарный подсчет
	int sorted_arr[N];
	for (int i = 0; i < size; i++) {
		sorted_arr[i] = arr[i];
	}
	std::sort(sorted_arr, sorted_arr + size);

	start = std::chrono::steady_clock::now();

	// Поиск границы 'a'
	int left = 0, right = size - 1;
	int border_a = size;
	while (left <= right) {
		int mid = left + (right - left) / 2;
		if (sorted_arr[mid] >= a) {
			border_a = mid;
			right = mid - 1;
		}
		else {
			left = mid + 1;
		}
	}

	// Поиск границы 'b'
	left = 0; right = size - 1;
	int border_b = size;
	while (left <= right) {
		int mid = left + (right - left) / 2;
		if (sorted_arr[mid] > b) {
			border_b = mid;
			right = mid - 1;
		}
		else {
			left = mid + 1;
		}
	}

	end = std::chrono::steady_clock::now();
	auto bin_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

	std::cout << "Binary: <" << a << ": " << border_a << "; >" << b << ": " << (size - border_b) << "\n";
	std::cout << "Time: " << bin_time << " nc\n";
}


int binary_search(const int arr[], int size, int target) {
	int left = 0;
	int right = size - 1;
	while (left <= right) {
		int mid = left + (right - left) / 2;
		if (arr[mid] == target) return mid;
		if (arr[mid] < target) left = mid + 1;
		else right = mid - 1;
	}
	return -1;
}


void search_number(const int arr[], int size, int target) {
	// Линейный
	auto start = std::chrono::steady_clock::now();
	bool found_lin = false;
	for (int k = 0; k < 10000; k++) {
		found_lin = false;
		for (int i = 0; i < size; i++) {
			if (arr[i] == target) {
				found_lin = true; break;
			}
		}
	}
	auto end = std::chrono::steady_clock::now();
	auto lin_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count() / 10000.0;

	std::cout << "Linear search: " << (found_lin ? "found" : "not found") << " Time: " << lin_time << " nc\n";

	// Бинарный
	int sorted_arr[N];
	for (int i = 0; i < size; i++)
		sorted_arr[i] = arr[i];
	std::sort(sorted_arr, sorted_arr + size);

	start = std::chrono::steady_clock::now();
	bool found_bin = false;
	for (int k = 0; k < 10000; k++) {
		found_bin = (binary_search(sorted_arr, size, target) != -1);
	}
	end = std::chrono::steady_clock::now();
	auto bin_time = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count() / 10000.0;

	std::cout << "Binary search: " << (found_bin ? "found" : "not found") << " Time: " << bin_time << " nc\n";
}


void swap_elements(int arr[], int size, int i, int j) {
	if (i < 0 || i >= size || j < 0 || j >= size) {
		std::cout << "incorrect indices\n";
		return;
	}

	auto start = std::chrono::steady_clock::now();
	for (int k = 0; k < 100000; k++) {
		std::swap(arr[i], arr[j]);
	}
	auto end = std::chrono::steady_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

	std::cout << "average time per swap: " << duration / 100000.0 << " ns\n";
}

// ==========================================
// Этап 9: Индивидуальное задание (пункт 7)
// ==========================================

void run_it_7(const int arr[]) {
	std::cout << "--- Individual task 7 ---\n\n";

	int min_val = arr[0], max_val = arr[0];
	for (int i = 1; i < N; i++) {
		if (arr[i] < min_val) min_val = arr[i];
		if (arr[i] > max_val) max_val = arr[i];
	}
	std::cout << "dif max-min before inversion: " << (max_val - min_val) << "\n";

	int inverted_arr[N];
	for (int i = 0; i < N; i++)
		inverted_arr[i] = arr[i];
	for (int i = 0; i < N / 2; i++) {
		std::swap(inverted_arr[i], inverted_arr[N - 1 - i]);
	}

	std::cout << "\ninverted array (the first 20): ";
	for (int i = 0; i < 20; i++)
		std::cout << inverted_arr[i] << " ";
	std::cout << "...\n";

	min_val = inverted_arr[0];
	max_val = inverted_arr[0];
	for (int i = 0; i < N; i++) {
		if (inverted_arr[i] < min_val) min_val = inverted_arr[i];
		if (inverted_arr[i] > max_val) max_val = inverted_arr[i];
	}
	std::cout << "dif max-min after inversion: " << (max_val - min_val) << "\n";
	std::cout << "The difference did not change, as the highest and lowest values remained the same.\n";
}

// ======================
// Этап 10: Меню и замеры
// ======================

void run_sorting_benchmarks() {
	int original[N];
	generate_array(original);
	std::cout << "\nThe array has been generated.\n";
	std::cout << "\n--- Benchmarks sorting ---\n";

	int copy1[N];
	copy_array(original, copy1);
	auto start1 = std::chrono::steady_clock::now();
	bubble_sort(copy1, N);
	auto end1 = std::chrono::steady_clock::now();
	std::cout << std::left << std::setw(20) << "Bubble" << ": "
		<< std::chrono::duration_cast<std::chrono::microseconds>(end1 - start1).count() << " us\n";

	int copy2[N];
	copy_array(original, copy2);
	auto start2 = std::chrono::steady_clock::now();
	insertion_sort(copy2, N);
	auto end2 = std::chrono::steady_clock::now();
	std::cout << std::left << std::setw(20) << "Insertion" << ": "
		<< std::chrono::duration_cast<std::chrono::microseconds>(end2 - start2).count() << " us\n";

	int copy3[N];
	copy_array(original, copy3);
	auto start3 = std::chrono::steady_clock::now();
	selection_sort(copy3, N);
	auto end3 = std::chrono::steady_clock::now();
	std::cout << std::left << std::setw(20) << "Selection" << ": "
		<< std::chrono::duration_cast<std::chrono::microseconds>(end3 - start3).count() << " us\n";

	int copy4[N];
	copy_array(original, copy4);
	auto start4 = std::chrono::steady_clock::now();
	shaker_sort(copy4, N);
	auto end4 = std::chrono::steady_clock::now();
	std::cout << std::left << std::setw(20) << "Shaker" << ": "
		<< std::chrono::duration_cast<std::chrono::microseconds>(end4 - start4).count() << " us\n";

	int copy5[N];
	copy_array(original, copy5);
	auto start5 = std::chrono::steady_clock::now();
	quick_sort(copy5, N);
	auto end5 = std::chrono::steady_clock::now();
	std::cout << std::left << std::setw(20) << "Quick" << ": "
		<< std::chrono::duration_cast<std::chrono::microseconds>(end5 - start5).count() << " us\n";

	int copy6[N];
	copy_array(original, copy6);
	auto start6 = std::chrono::steady_clock::now();
	std::sort(copy6, copy6 + N);
	auto end6 = std::chrono::steady_clock::now();
	std::cout << std::left << std::setw(20) << "std::sort" << ": "
		<< std::chrono::duration_cast<std::chrono::microseconds>(end6 - start6).count() << " us\n";

	std::cout << "------------------------\n";
}


int main() {
	int current_array[N];

	while (true) {
		std::cout << "\n=== MAIN MENU ===\n";
		std::cout << "1. Generate a new array and output it.\n";
		std::cout << "2. Run measurements for all sortings.\n";
		std::cout << "3. Min/Max and Average search (Stage 4-5)\n";
		std::cout << "4. Number Search (Linear vs Binary) (Stage 7)\n";
		std::cout << "5. Counting elements < a and > b (Stage 6)\n";
		std::cout << "6. Element exchange test (Stage 8)\n";
		std::cout << "7. Individual task: Array inversion (Point 7)\n";
		std::cout << "0. Exit\n";
		std::cout << "Choice: ";

		int choice;
		std::cin >> choice;

		if (choice == 0) break;

		std::cout << "\n";
		
		switch (choice) {
			case 1:
				generate_array(current_array);
				std::cout << "Array:\n";
				print_array(current_array);
				break;

			case 2:
				run_sorting_benchmarks();
				break;

			case 3:
				find_min_max_unsorted(current_array, N);
				{
					int sorted_arr[N];
					copy_array(current_array, sorted_arr);
					std::sort(sorted_arr, sorted_arr + N);
					std::cout << "In sorted: Min = " << sorted_arr[0] << ", Max = " << sorted_arr[N - 1] << " Time: 0 ns, O(1)\n";
				}
				break;

			case 4:
				int target;
				std::cout << "Enter a number to search for: ";
				std::cin >> target;

				search_number(current_array, N, target);
				break;

			case 5:
				int a, b;
				std::cout << "Enter a and b: ";
				std::cin >> a >> b;
				std::cout << "\n";

				count_less_greater(current_array, N, a, b);
				break;
		
			case 6:
				int idx1, idx2;
				std::cout << "Enter two indices (0-" << N - 1 << "): ";
				std::cin >> idx1 >> idx2;
				std::cout << "\n";

				swap_elements(current_array, N, idx1, idx2);
				break;

			case 7:
				run_it_7(current_array);
				break;

			default:
				std::cout << "Invalid input\n";
		}
	}
	return 0;
}