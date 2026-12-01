#include <iostream>
#include <vector>
#include <random>
using namespace std;

vector<int> divide(vector<int> data, const vector<int>& G) {
    int N = static_cast<int>(data.size());
    int n = static_cast<int>(G.size());

    // Деление по модулю 2: вместо вычитания используем XOR.
    for (int i = 0; i <= N - n; i++) {
        if (data[i] == 1) {
            for (int j = 0; j < n; j++) {
                data[i + j] = data[i + j] ^ G[j];
            }
        }
    }

    vector<int> remainder;
    for (int i = N - n + 1; i < N; i++) {
        remainder.push_back(data[i]);
    }
    return remainder;
}

bool has_error(const vector<int>& remainder) {
    for (int bit : remainder) {
        if (bit != 0) {
            return true;
        }
    }
    return false;
}

void print_bits(const vector<int>& data) {
    for (int bit : data) {
        cout << bit;
    }
    cout << endl;
}

int main() {
    int variant = 9;
    // G(x) = x^7 + x^5 + x^3 + x^2 + x + 1.
    vector<int> G = {1, 0, 1, 0, 1, 1, 1, 1};
    int crc_length = static_cast<int>(G.size()) - 1;

    // Фиксируем начальное состояние для повторяемости результатов.
    mt19937 gen(variant);
    uniform_int_distribution<int> bit(0, 1);

    cout << "Порождающий полином G: ";
    print_bits(G);
    cout << "Длина CRC: " << crc_length << " бит" << endl;

    for (int N : {20 + variant, 250}) {
        vector<int> data;
        for (int i = 0; i < N; i++) {
            data.push_back(bit(gen));
        }

        cout << "\nN = " << N << endl;
        cout << "Исходные данные: ";
        print_bits(data);

        // На передатчике дописываем нули и вычисляем CRC.
        vector<int> padded = data;
        for (int i = 0; i < crc_length; i++) {
            padded.push_back(0);
        }
        vector<int> crc = divide(padded, G);

        cout << "CRC: ";
        print_bits(crc);

        vector<int> packet = data;
        packet.insert(packet.end(), crc.begin(), crc.end());
        cout << "Пакет с CRC (" << N + crc_length << " бит): ";
        print_bits(packet);

        // На приёмнике делим весь пакет, новые нули не добавляем.
        vector<int> remainder = divide(packet, G);
        cout << "Остаток на приёмнике: ";
        print_bits(remainder);
        if (has_error(remainder)) {
            cout << "Ошибка обнаружена" << endl;
        } else {
            cout << "Ошибок не обнаружено" << endl;
        }

        if (N == 250) {
            int detected = 0;
            int missed = 0;

            // Каждый опыт начинаем с исправного пакета.
            for (int i = 0; i < N + crc_length; i++) {
                vector<int> received = packet;
                received[i] = received[i] ^ 1;
                remainder = divide(received, G);

                if (has_error(remainder)) {
                    detected++;
                } else {
                    missed++;
                }
            }

            cout << "\nПоочерёдное искажение одного бита в позициях 0.."
                 << N + crc_length - 1 << endl;
            cout << "Количество проверок: " << detected + missed << endl;
            cout << "Обнаружено ошибок: " << detected << endl;
            cout << "Не обнаружено ошибок: " << missed << endl;
        }
    }
    return 0;
}
