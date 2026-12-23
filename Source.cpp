#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <locale>
using namespace std;

//Сортировка пузырьком (Bubble Sort)
void bubbleSort(vector<int>& arr)
{
    int n = arr.size();
    for (int i = 0; i < n - 1; ++i)
    {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

//Сортировка расческой (Comb Sort)
void combSort(vector<int>& arr)
{
    int n = arr.size();
    int gap = n;
    const double factor = 1.247;
    bool swapped = true;

    while (gap > 1 || swapped)
    {
        gap = int(gap / factor);
        if (gap < 1) gap = 1;

        swapped = false;
        for (int i = 0; i + gap < n; ++i)
        {
            if (arr[i] > arr[i + gap])
            {
                swap(arr[i], arr[i + gap]);
                swapped = true;
            }
        }
    }
}

void add_to_file(ofstream& file, int size, int avgBubble, int avgComb)
{
    file << size << ";" << avgBubble << ";" << avgComb << "\n";
}

int main()
{
    setlocale(LC_ALL, "rus");

    ofstream file("courseWork.csv"); //Записываем данные теста в файл Excel
    file << "Размер;Алгоритм А (Bubble Sort);Алгоритм Б (Comb Sort)\n";

    vector<int> sizes = { 10, 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000 };
    int runs = 1000; //Количество генераций для усреднения результата

    random_device rd;
    mt19937 gen(rd());

    for (int size : sizes)
    {
        long long totalBubble = 0;
        long long totalComb = 0;

        for (int r = 0; r < runs; ++r)
        {
            //Генерируем массив для каждого прогона
            vector<int> arr(size);
            for (int i = 0; i < size; ++i)
            {
                arr[i] = gen();
            }

            //Замеряем сортировку пузырьком
            vector<int> arrBubble = arr;
            auto startA = chrono::high_resolution_clock::now();
            bubbleSort(arrBubble);
            auto endA = chrono::high_resolution_clock::now();
            totalBubble += chrono::duration_cast<chrono::nanoseconds>(endA - startA).count();

            //Замеряем сортировку расчёской
            vector<int> arrComb = arr;
            auto startB = chrono::high_resolution_clock::now();
            combSort(arrComb);
            auto endB = chrono::high_resolution_clock::now();
            totalComb += chrono::duration_cast<chrono::nanoseconds>(endB - startB).count();
        }

        int avgBubble = totalBubble / runs;
        int avgComb = totalComb / runs;

        add_to_file(file, size, avgBubble, avgComb);
    }
    file.close();
    return 0;
}