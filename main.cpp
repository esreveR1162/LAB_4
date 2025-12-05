#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

void inputData(float* dayPtr, int cnt, int dayNum){
    cout << "Введите измерения в день " << dayNum << endl;
    for (int i = 0; i < cnt; i++) {
        cin >> *(dayPtr + i);
    }

}

float** newDataDoubleArray(int numDays, int cnt){
    float** data = new float*[numDays];

    for (int d = 0; d < numDays; d++){
        data[d] = new float[cnt];
    }

    return data;
} 

void deleteMem(float** data, int numDays){
    for (int d = 0; d < numDays; d++){
        delete[] data[d];
    }
    
    delete[] data;
}

float averageDay(float* row, int cnt){
    if (cnt == 0) {
        return 0.0;
    }

    float sum = 0.0;
    for (int i = 0; i < cnt; i++) {
        sum += *(row + i);
    }

    return sum / cnt;
}

float averageAll(float** data, int numDays, int cnt) {
    if (numDays == 0 || cnt == 0) {
        return 0.0;
    } 

    float totalSum = 0.0;
    for (int d = 0; d < numDays; d++) {
        for (int i = 0; i < cnt; i++) {
            totalSum += *(*(data + d) + i);
        }
    }

    return totalSum / (numDays * cnt);
}

void showHotDays(float** data, int numDays, int cnt) {
    if (numDays == 0 || cnt == 0) {
        return;
    }

    float averageAllTemp = averageAll(data, numDays, cnt);

    bool HotDays = false;

    for (int d = 0; d < numDays; d++ ) {
        float averageDayTemp = averageDay(data[d], cnt);

        if (averageDayTemp > averageAllTemp) {
            cout << "В день " << (d + 1) << " (Среднее = " << averageDayTemp << "°C)" << endl;
            HotDays = true;
        }
    }
    if (!HotDays) {
        cout << "Теплых дней не нет" << endl;
    }
}

int main() {

    cout << "========================================" << endl;
    cout << "     АНАЛИЗ ТЕМПЕРАТУР ПО ДНЯМ" << endl;
    cout << "========================================" << endl;

    int numDays, cnt;

    cout << "Введите кол-во ждней (Макс 30): " << endl;
    cin >> numDays;

    while (numDays > 30 || numDays <= 0) {
        cout << "Введите количество дней от 1 до 30" << endl;
        cin >> numDays;
    }

    cout << "Введите кол-во измерений (Макс 24): " << endl;
    cin >> cnt;

    while (cnt > 24 || cnt <= 0) {
        cout << "Введите количество измерений от 1 до 24" << endl;
        cin >> cnt;
    }

    float** DataTemp = newDataDoubleArray(numDays, cnt);

    cout << "\n" << string(40, '=') << endl;
    cout << "ВВЕДИТЕ ЗНАЧЕНИЯ" << endl;
    cout << string(40, '=') << "\n" << endl;

    for (int d = 0; d < numDays; d++) {
        inputData(DataTemp[d], cnt, d + 1);
    }

    cout << "\n" << string(40, '=') << endl;
    cout << "       РЕЗУЛЬТАТЫ АНАЛИЗА" << endl;
    cout << string(40, '=') << endl;

    float totalAvrg = averageAll(DataTemp, numDays, cnt);

    cout << fixed << setprecision(1);
    cout << "Общая средняя за все дни: " << totalAvrg << "°C" << endl;

    showHotDays(DataTemp, numDays, cnt);

    deleteMem(DataTemp, numDays);

    return 0;
}



