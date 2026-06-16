#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

const int BLOCK_SIZE = 16;

// Таблица S-box для AES
unsigned char sbox[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5,
    0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0,
    0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc,
    0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a,
    0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0,
    0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b,
    0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85,
    0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5,
    0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17,
    0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88,
    0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c,
    0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9,
    0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6,
    0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e,
    0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94,
    0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68,
    0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16
};

// Константы Rcon
unsigned char rcon[10] = {
    0x01, 0x02, 0x04, 0x08, 0x10,
    0x20, 0x40, 0x80, 0x1b, 0x36
};

// Генерация случайных байтов
vector<unsigned char> generateRandomBytes(int size) {
    vector<unsigned char> bytes(size);

    for (int i = 0; i < size; i++) {
        bytes[i] = rand() % 256;
    }

    return bytes;
}

// Вывод байтов в hex
void printBytes(const vector<unsigned char>& bytes, string title) {
    cout << title << ": ";

    for (int i = 0; i < bytes.size(); i++) {
        cout << hex << setw(2) << setfill('0') << (int)bytes[i] << " ";
    }

    cout << dec << setfill(' ') << endl;
}

// Запись ключа в файл
void saveKeyToFile(const vector<unsigned char>& key, string filename) {
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Ошибка открытия файла для записи ключа!" << endl;
        return;
    }

    for (int i = 0; i < key.size(); i++) {
        file << hex << setw(2) << setfill('0') << (int)key[i] << " ";
    }

    file.close();

    cout << "Ключ записан в файл: " << filename << endl;
}

// Перевод строки в байты
vector<unsigned char> stringToBytes(const string& text) {
    vector<unsigned char> bytes;

    for (int i = 0; i < text.size(); i++) {
        bytes.push_back((unsigned char)text[i]);
    }

    return bytes;
}

// Перевод байтов обратно в строку
string bytesToString(const vector<unsigned char>& bytes) {
    string result;

    for (int i = 0; i < bytes.size(); i++) {
        result += (char)bytes[i];
    }

    return result;
}

// Вывод State
void printState(unsigned char state[4][4], string title) {
    cout << title << ":" << endl;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            cout << hex << setw(2) << setfill('0') << (int)state[i][j] << " ";
        }
        cout << endl;
    }

    cout << dec << setfill(' ') << endl;
}

// Перевод 16 байт в State 4x4
void bytesToState(const vector<unsigned char>& bytes, unsigned char state[4][4]) {
    for (int i = 0; i < 16; i++) {
        state[i % 4][i / 4] = bytes[i];
    }
}

// Перевод State обратно в 16 байт
vector<unsigned char> stateToBytes(unsigned char state[4][4]) {
    vector<unsigned char> bytes(16);

    for (int i = 0; i < 16; i++) {
        bytes[i] = state[i % 4][i / 4];
    }

    return bytes;
}

// SubBytes
void subBytes(unsigned char state[4][4]) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            state[i][j] = sbox[state[i][j]];
        }
    }
}

// AddRoundKey
void addRoundKey(unsigned char state[4][4], unsigned char roundKey[4][4]) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            state[i][j] = state[i][j] ^ roundKey[i][j];
        }
    }
}

// ShiftRows
void shiftRows(unsigned char state[4][4]) {
    unsigned char temp;

    temp = state[1][0];
    state[1][0] = state[1][1];
    state[1][1] = state[1][2];
    state[1][2] = state[1][3];
    state[1][3] = temp;

    temp = state[2][0];
    state[2][0] = state[2][2];
    state[2][2] = temp;

    temp = state[2][1];
    state[2][1] = state[2][3];
    state[2][3] = temp;

    temp = state[3][3];
    state[3][3] = state[3][2];
    state[3][2] = state[3][1];
    state[3][1] = state[3][0];
    state[3][0] = temp;
}

// Умножение в поле Галуа
unsigned char gmul(unsigned char a, unsigned char b) {
    unsigned char result = 0;

    for (int i = 0; i < 8; i++) {
        if (b & 1) {
            result ^= a;
        }

        bool highBit = a & 0x80;
        a <<= 1;

        if (highBit) {
            a ^= 0x1b;
        }

        b >>= 1;
    }

    return result;
}

// MixColumns
void mixColumns(unsigned char state[4][4]) {
    unsigned char temp[4];

    for (int j = 0; j < 4; j++) {
        temp[0] = gmul(0x02, state[0][j]) ^ gmul(0x03, state[1][j]) ^ state[2][j] ^ state[3][j];
        temp[1] = state[0][j] ^ gmul(0x02, state[1][j]) ^ gmul(0x03, state[2][j]) ^ state[3][j];
        temp[2] = state[0][j] ^ state[1][j] ^ gmul(0x02, state[2][j]) ^ gmul(0x03, state[3][j]);
        temp[3] = gmul(0x03, state[0][j]) ^ state[1][j] ^ state[2][j] ^ gmul(0x02, state[3][j]);

        for (int i = 0; i < 4; i++) {
            state[i][j] = temp[i];
        }
    }
}

// RotWord
void rotWord(unsigned char word[4]) {
    unsigned char temp = word[0];

    word[0] = word[1];
    word[1] = word[2];
    word[2] = word[3];
    word[3] = temp;
}

// SubWord
void subWord(unsigned char word[4]) {
    for (int i = 0; i < 4; i++) {
        word[i] = sbox[word[i]];
    }
}

// Расширение ключа AES128
void keyExpansion(const vector<unsigned char>& key, unsigned char roundKeys[176]) {
    for (int i = 0; i < 16; i++) {
        roundKeys[i] = key[i];
    }

    int bytesGenerated = 16;
    int rconIndex = 0;
    unsigned char temp[4];

    while (bytesGenerated < 176) {
        for (int i = 0; i < 4; i++) {
            temp[i] = roundKeys[bytesGenerated - 4 + i];
        }

        if (bytesGenerated % 16 == 0) {
            rotWord(temp);
            subWord(temp);
            temp[0] = temp[0] ^ rcon[rconIndex];
            rconIndex++;
        }

        for (int i = 0; i < 4; i++) {
            roundKeys[bytesGenerated] = roundKeys[bytesGenerated - 16] ^ temp[i];
            bytesGenerated++;
        }
    }
}

// Получение раундового ключа
void getRoundKey(unsigned char roundKeys[176], int round, unsigned char roundKey[4][4]) {
    int start = round * 16;

    for (int i = 0; i < 16; i++) {
        roundKey[i % 4][i / 4] = roundKeys[start + i];
    }
}

// Вывод всех раундовых ключей
void printRoundKeys(unsigned char roundKeys[176]) {
    cout << "\nСгенерированные раундовые ключи:" << endl;

    for (int round = 0; round <= 10; round++) {
        cout << "Раундовый ключ " << round << ": ";

        for (int i = 0; i < 16; i++) {
            cout << hex << setw(2) << setfill('0')
                 << (int)roundKeys[round * 16 + i] << " ";
        }

        cout << dec << setfill(' ') << endl;
    }
}

// Шифрование одного блока AES128
vector<unsigned char> encryptBlock(const vector<unsigned char>& block, unsigned char roundKeys[176]) {
    unsigned char state[4][4];
    unsigned char roundKey[4][4];

    bytesToState(block, state);

    cout << "\n=== Шифрование одного блока AES ===" << endl;
    printState(state, "Начальный State");

    getRoundKey(roundKeys, 0, roundKey);
    addRoundKey(state, roundKey);
    printState(state, "State после начального AddRoundKey");

    for (int round = 1; round <= 9; round++) {
        cout << "\nРаунд " << round << endl;

        subBytes(state);
        printState(state, "После SubBytes");

        shiftRows(state);
        printState(state, "После ShiftRows");

        mixColumns(state);
        printState(state, "После MixColumns");

        getRoundKey(roundKeys, round, roundKey);
        addRoundKey(state, roundKey);
        printState(state, "После AddRoundKey");
    }

    cout << "\nФинальный раунд 10" << endl;

    subBytes(state);
    printState(state, "После SubBytes");

    shiftRows(state);
    printState(state, "После ShiftRows");

    getRoundKey(roundKeys, 10, roundKey);
    addRoundKey(state, roundKey);
    printState(state, "После финального AddRoundKey");

    return stateToBytes(state);
}

// PKCS7 Padding
void addPKCS7Padding(vector<unsigned char>& data) {
    int padding = BLOCK_SIZE - (data.size() % BLOCK_SIZE);

    if (padding == 0) {
        padding = BLOCK_SIZE;
    }

    for (int i = 0; i < padding; i++) {
        data.push_back((unsigned char)padding);
    }
}

// Удаление PKCS7 Padding
void removePKCS7Padding(vector<unsigned char>& data) {
    if (data.empty()) {
        return;
    }

    int padding = data[data.size() - 1];

    if (padding < 1 || padding > BLOCK_SIZE) {
        return;
    }

    for (int i = 0; i < padding; i++) {
        data.pop_back();
    }
}

// XOR двух блоков
vector<unsigned char> xorBlocks(const vector<unsigned char>& a, const vector<unsigned char>& b) {
    vector<unsigned char> result(BLOCK_SIZE);

    for (int i = 0; i < BLOCK_SIZE; i++) {
        result[i] = a[i] ^ b[i];
    }

    return result;
}

// Шифрование в режиме CFB
vector<unsigned char> encryptCFB(vector<unsigned char> plaintext,
                                 const vector<unsigned char>& iv,
                                 unsigned char roundKeys[176]) {
    addPKCS7Padding(plaintext);

    vector<unsigned char> ciphertext;
    vector<unsigned char> previousBlock = iv;

    cout << "\n=== Шифрование в режиме CFB ===" << endl;

    for (int i = 0; i < plaintext.size(); i += BLOCK_SIZE) {
        vector<unsigned char> plaintextBlock(BLOCK_SIZE);

        for (int j = 0; j < BLOCK_SIZE; j++) {
            plaintextBlock[j] = plaintext[i + j];
        }

        printBytes(plaintextBlock, "\nБлок открытого текста");

        vector<unsigned char> encryptedPrevious = encryptBlock(previousBlock, roundKeys);

        printBytes(encryptedPrevious, "AES(IV или предыдущий блок)");

        vector<unsigned char> cipherBlock = xorBlocks(plaintextBlock, encryptedPrevious);

        printBytes(cipherBlock, "Блок шифротекста после XOR");

        for (int j = 0; j < BLOCK_SIZE; j++) {
            ciphertext.push_back(cipherBlock[j]);
        }

        previousBlock = cipherBlock;
    }

    return ciphertext;
}

// Расшифрование в режиме CFB
vector<unsigned char> decryptCFB(const vector<unsigned char>& ciphertext,
                                 const vector<unsigned char>& iv,
                                 unsigned char roundKeys[176]) {
    vector<unsigned char> plaintext;
    vector<unsigned char> previousBlock = iv;

    cout << "\n=== Расшифрование в режиме CFB ===" << endl;

    for (int i = 0; i < ciphertext.size(); i += BLOCK_SIZE) {
        vector<unsigned char> cipherBlock(BLOCK_SIZE);

        for (int j = 0; j < BLOCK_SIZE; j++) {
            cipherBlock[j] = ciphertext[i + j];
        }

        printBytes(cipherBlock, "\nБлок шифротекста");

        vector<unsigned char> encryptedPrevious = encryptBlock(previousBlock, roundKeys);

        printBytes(encryptedPrevious, "AES(IV или предыдущий блок)");

        vector<unsigned char> plainBlock = xorBlocks(cipherBlock, encryptedPrevious);

        printBytes(plainBlock, "Блок открытого текста после XOR");

        for (int j = 0; j < BLOCK_SIZE; j++) {
            plaintext.push_back(plainBlock[j]);
        }

        previousBlock = cipherBlock;
    }

    removePKCS7Padding(plaintext);

    return plaintext;
}

int main() {
    srand(time(0));

    int choice;
    string text;

    vector<unsigned char> key = generateRandomBytes(BLOCK_SIZE);
    vector<unsigned char> iv = generateRandomBytes(BLOCK_SIZE);

    unsigned char roundKeys[176];

    keyExpansion(key, roundKeys);

    cout << "Лабораторная работа 6" << endl;
    cout << "Задание 2, вариант 2" << endl;
    cout << "AES128 в режиме CFB" << endl;
    cout << endl;

    printBytes(key, "Сгенерированный ключ");
    printBytes(iv, "Вектор инициализации IV");

    saveKeyToFile(key, "key.txt");
    printRoundKeys(roundKeys);

    cout << endl;
    cout << "1 - Проверить шифрование одного блока AES128" << endl;
    cout << "2 - Зашифровать и расшифровать текст в режиме CFB" << endl;
    cout << "Выберите действие: ";
    cin >> choice;

    cin.ignore();

    switch (choice) {
        case 1: {
            cout << "Введите текст: ";
            getline(cin, text);

            vector<unsigned char> block = stringToBytes(text);

            while (block.size() < BLOCK_SIZE) {
                block.push_back(0);
            }

            if (block.size() > BLOCK_SIZE) {
                block.resize(BLOCK_SIZE);
            }

            vector<unsigned char> encryptedBlock = encryptBlock(block, roundKeys);

            printBytes(encryptedBlock, "\nЗашифрованный блок");
            break;
        }

        case 2: {
            cout << "Введите исходный текст: ";
            getline(cin, text);

            vector<unsigned char> plaintext = stringToBytes(text);

            vector<unsigned char> ciphertext = encryptCFB(plaintext, iv, roundKeys);

            cout << "\nИтоговый зашифрованный текст в hex:" << endl;
            printBytes(ciphertext, "Ciphertext");

            vector<unsigned char> decrypted = decryptCFB(ciphertext, iv, roundKeys);

            cout << "\nРасшифрованный текст:" << endl;
            cout << bytesToString(decrypted) << endl;

            break;
        }

        default:
            cout << "Неверный выбор!" << endl;
            break;
    }

    return 0;
}