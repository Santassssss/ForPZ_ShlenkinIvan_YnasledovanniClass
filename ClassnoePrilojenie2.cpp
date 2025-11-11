#include <iostream>

class dArray {
public:
    dArray(unsigned int size) : size(size) {
        numbers = new int[size];
    }

    ~dArray() {
        delete[] numbers;
    }

    void showDNums() const {
        for (int i{}; i < size; ++i) {
            std::cout << *(numbers + i) << " ";
        }
        std::cout << "\n";
        return;
    }

    void setValue(int ind, int value) {
        if ((value >= -100 && value <= 100) && (0 <= ind && ind <= size - 1)) {
            *(numbers + ind) = value;
        }
    }

    int getValue(int ind) const {
        if (0 <= ind && ind <= size - 1) {
            return *(numbers + ind);
        }
        return 0;
    }

    void addToArray(int value) {
        if (value >= -100 && value <= 100) {
            int* newNumbers{ new int[size + 1] };
            for (int i{}; i < size; ++i) {
                *(newNumbers + i) = *(numbers + i);
            }
            *(newNumbers + size) = value;
            delete[] numbers;
            numbers = newNumbers;
            size = size + 1;
        }

    }

    void sumArrays(dArray arr) {
        for (int i{}; i < std::min(arr.size, size); ++i) {
            *(numbers + i) += *(arr.numbers + i);
        }
    }

    void difArrays(dArray arr) {
        for (int i{}; i < std::min(arr.size, size); ++i) {
            *(numbers + i) -= *(arr.numbers + i);
        }
    }

    dArray(const dArray& arr) {
        size = arr.size;
        numbers = new int[size];
        for (int i{}; i < size; ++i) {
            *(numbers + i) = *(arr.numbers + i);
        }
    }


    unsigned int size;
    int* numbers;
};

class ExtendedArray : public dArray {
public:
    ExtendedArray(unsigned int size) : dArray(size) {}

    ExtendedArray(const dArray& arr) : dArray(arr) {}

    double getAverage() const {
        if (size == 0) return 0.0;

        double sum = 0;
        for (int i{}; i < size; ++i) {
            sum += *(numbers + i);
        }
        return sum / size;
    }

    double getMedian() {
        if (size == 0) return 0.0;

        int* temp = new int[size];
        for (int i{}; i < size; ++i) {
            *(temp + i) = *(numbers + i);
        }

        for (int i = 0; i < size - 1; ++i) {
            for (int j = 0; j < size - i - 1; ++j) {
                if (*(temp + j) > *(temp + j + 1)) {
                    int swap = *(temp + j);
                    *(temp + j) = *(temp + j + 1);
                    *(temp + j + 1) = swap;
                }
            }
        }

        double median;
        if (size % 2 == 0) {
            median = (*(temp + size / 2 - 1) + *(temp + size / 2)) / 2.0;
        }
        else {
            median = *(temp + size / 2);
        }

        delete[] temp;
        return median;
    }

    int getMin() const {
        if (size == 0) return 0;

        int minVal = *numbers;
        for (int i{ 1 }; i < size; ++i) {
            if (*(numbers + i) < minVal) {
                minVal = *(numbers + i);
            }
        }
        return minVal;
    }

    int getMax() const {
        if (size == 0) return 0;

        int maxVal = *numbers;
        for (int i{ 1 }; i < size; ++i) {
            if (*(numbers + i) > maxVal) {
                maxVal = *(numbers + i);
            }
        }
        return maxVal;
    }
};

int main()
{
    ExtendedArray arr1{ 5 };
    for (int i{}; i < arr1.size; ++i) {
        *(arr1.numbers + i) = rand() % 201 - 100;
    }
    // Для проверки сеттера

    arr1.showDNums();
    arr1.setValue(2, 20);
    arr1.showDNums();

    // Для проверки геттера

    arr1.showDNums();
    std::cout << arr1.getValue(4) << std::endl;

    // Для проверки конструктора копирования

    arr1.showDNums();
    ExtendedArray arr2{ arr1 };
    arr2.showDNums();

    // Для проверки добавления значения в конец

    arr1.addToArray(3);
    arr1.showDNums();

    //Сложение и вычитание
    arr1.difArrays(arr2);
    arr1.showDNums();
    arr1.sumArrays(arr2);
    arr1.showDNums();

    // Проверка новых методов
    std::cout << "Average: " << arr1.getAverage() << std::endl;
    std::cout << "Median: " << arr1.getMedian() << std::endl;
    std::cout << "Min: " << arr1.getMin() << std::endl;
    std::cout << "Max: " << arr1.getMax() << std::endl;
}
