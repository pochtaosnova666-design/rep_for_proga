#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <iomanip>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

bool letter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool digit(char c) {
    return c >= '0' && c <= '9';
}

char lowerLetter(char c) {
    if (c >= 'A' && c <= 'Z')
        return c - 'A' + 'a';
    return c;
}

char upperLetter(char c) {
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 'A';
    return c;
}

bool spaceChar(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

bool punctuation(char c) {
    return c == '.' || c == ',' || c == '!' || c == '?' ||
           c == ':' || c == ';' || c == '-';
}

bool readText(string& text) {
    string choice, name, line;
    while (true) {
        cout << "1. Ввод с клавиатуры\n2. Ввод из файла\n0. Выход\nВыбор: ";
        if (!getline(cin, choice))
            return false;
        if (choice.length() != 1)
            continue;
        if (choice[0] == '0')
            return false;
        if (choice[0] == '1') {
            cout << "Введите от 1 до 50 слов и поставьте точку в конце:\n";
            return bool(getline(cin, text));
        }
        if (choice[0] == '2') {
            cout << "Имя файла: ";
            getline(cin, name);
            ifstream file(name);
            if (!file) {
                cout << "Не удалось открыть файл.\n";
                continue;
            }
            text = "";
            while (getline(file, line)) {
                if (text.length() > 0)
                    text += ' ';
                for (int i = 0; i < (int)line.length(); i++) {
                    if (line[i] != '\r')
                        text += line[i];
                }
            }
            return true;
        }
        cout << "Выберите 1, 2 или 0.\n";
    }
}

// Пропускаем метку UTF-8 в начале файла и записываем многоточие тремя точками.
string normalizeInput(const string& input) {
    string text;
    int i = 0;
    string bom = "\xEF\xBB\xBF";
    string dots = "…";
    if (input.length() >= 3 && input[0] == bom[0] &&
        input[1] == bom[1] && input[2] == bom[2])
        i = 3;
    while (i < (int)input.length()) {
        if (i + 2 < (int)input.length() && input[i] == dots[0] &&
            input[i + 1] == dots[1] && input[i + 2] == dots[2]) {
            text += "...";
            i += 3;
        } else {
            text += input[i];
            i++;
        }
    }
    return text;
}

// Сохраняем исходные слова и отдельно собираем исправленную строку.
bool prepare(const string& text, string words[], int& n, string& edited) {
    int len = text.length();
    while (len > 0 && spaceChar(text[len - 1]))
        len--;
    if (len == 0 || text[len - 1] != '.') {
        cout << "В конце текста нужна точка.\n";
        return false;
    }

    n = 0;
    edited = "";
    int i = 0;
    while (i < len) {
        if (spaceChar(text[i])) {
            i++;
        } else if (punctuation(text[i])) {
            int start = i;
            while (i < len && punctuation(text[i]))
                i++;
            if (i - start >= 3 && text[start] == '.' &&
                text[start + 1] == '.' && text[start + 2] == '.')
                edited += "...";
            else if (i == len)
                edited += '.';
            else
                edited += text[start];
        } else if (letter(text[i]) || digit(text[i])) {
            if (n == 50) {
                cout << "Слишком много слов. Максимум 50.\n";
                return false;
            }
            if (edited.length() > 0)
                edited += ' ';
            words[n] = "";
            bool first = true;
            while (i < len && (letter(text[i]) || digit(text[i]))) {
                char c = text[i];
                words[n] += c;
                if (letter(c)) {
                    if (first)
                        c = upperLetter(c);
                    else
                        c = lowerLetter(c);
                    first = false;
                }
                edited += c;
                i++;
            }
            if (words[n].length() > 10) {
                cout << "В слове допускается до 10 символов.\n";
                return false;
            }
            n++;
        } else {
            cout << "Используйте латинские буквы, цифры и знаки препинания.\n";
            return false;
        }
    }
    if (n == 0)
        cout << "Нужно хотя бы одно слово.\n";
    return n > 0;
}

// -1: первое слово раньше, 0: слова равны, 1: второе раньше.
int compareWords(const string& a, const string& b) {
    int i = 0;
    while (i < (int)a.length() && i < (int)b.length()) {
        if (lowerLetter(a[i]) < lowerLetter(b[i]))
            return -1;
        if (lowerLetter(a[i]) > lowerLetter(b[i]))
            return 1;
        i++;
    }
    if (a.length() < b.length())
        return -1;
    if (a.length() > b.length())
        return 1;
    return 0;
}

void selectWords(const string words[], int n) {
    cout << "В обратном порядке: ";
    for (int i = n - 1; i >= 0; i--)
        cout << words[i] << ' ';

    string sorted[50];
    for (int i = 0; i < n; i++)
        sorted[i] = words[i];

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (compareWords(sorted[j], sorted[j + 1]) > 0) {
                string temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }
    cout << "\nПо алфавиту: ";
    for (int i = 0; i < n; i++)
        cout << sorted[i] << ' ';

    string letters, numbers, mixed, repeated, firstRepeated;
    for (int i = 0; i < n; i++) {
        string w = words[i];
        int count[26] = {};
        int digits = 0;
        int first = -1;
        bool repeat = false;
        for (int j = 0; j < (int)w.length(); j++) {
            if (digit(w[j])) {
                digits++;
            } else {
                int k = lowerLetter(w[j]) - 'a';
                if (first == -1)
                    first = k;
                count[k]++;
                if (count[k] > 1)
                    repeat = true;
            }
        }
        if (digits == 0)
            letters += w + " ";
        else if (digits == (int)w.length())
            numbers += w + " ";
        else
            mixed += w + " ";

        if (repeat)
            repeated += w + " ";
        if (first != -1 && count[first] > 1)
            firstRepeated += w + " ";
    }
    cout << "\nБез цифр: " << letters;
    cout << "\nЕсть одинаковые буквы: " << repeated;
    cout << "\nПовторяется первая буква: " << firstRepeated;
    cout << "\nБуквы, числа, смешанные слова: " << letters << numbers << mixed << '\n';
}

void transformWords(const string words[], int n) {
    string removeChars;
    cout << "Какие буквы и цифры удалить? ";
    getline(cin, removeChars);

    string capitals, shorterWords, replaced, moved;
    cout << "Длины слов:\n";
    for (int i = 0; i < n; i++) {
        string w = words[i];
        cout << w << " - " << w.length() << '\n';
        string upperWord = w;
        string left, changed, letters, numbers;
        bool first = true;
        for (int j = 0; j < (int)w.length(); j++) {
            char c = w[j];
            if (first && letter(c)) {
                upperWord[j] = upperLetter(c);
                first = false;
            }
            bool eraseChar = false;
            for (int k = 0; k < (int)removeChars.length(); k++) {
                if (lowerLetter(c) == lowerLetter(removeChars[k])) {
                    eraseChar = true;
                    break;
                }
            }
            if (!eraseChar)
                left += c;

            if (c >= '1' && c <= '9')
                changed += char('a' + (c - '1'));
            else
                changed += c;

            if (digit(c))
                numbers += c;
            else
                letters += c;
        }
        capitals += upperWord + " ";
        if (left.length() > 0)
            shorterWords += left + " ";
        replaced += changed + " ";
        moved += letters + numbers + " ";
    }
    cout << "Первая буква прописная: " << capitals << '\n';
    cout << "После удаления: " << shorterWords << '\n';
    cout << "Замена цифр: " << replaced << '\n';
    cout << "Цифры в конце: " << moved << '\n';

    cout << "Слова по вертикали:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < (int)words[i].length(); j++)
            cout << words[i][j] << '\n';
        cout << '\n';
    }

    int columns = 2;
    if (n >= 6)
        columns = 3;
    cout << "Слова по колонкам:\n";
    for (int i = 0; i < n; i++) {
        cout << setw(12) << words[i];
        if ((i + 1) % columns == 0)
            cout << '\n';
    }
    cout << '\n';
}

void uniqueWords(const string words[], int n) {
    cout << "Без повторов: ";
    for (int i = 0; i < n; i++) {
        bool seen = false;
        for (int j = 0; j < i; j++) {
            if (compareWords(words[i], words[j]) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen)
            cout << words[i] << ' ';
    }
    cout << '\n';
}

vector<int> linearSearch(const string& text, const string& pattern) {
    vector<int> positions;
    int n = text.length();
    int m = pattern.length();
    if (m == 0 || m > n)
        return positions;
    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m && text[i + j] == pattern[j])
            j++;
        if (j == m)
            positions.push_back(i);
    }
    return positions;
}

vector<int> kmp(const string& text, const string& pattern) {
    vector<int> positions;
    int n = text.length();
    int m = pattern.length();
    if (m == 0 || m > n)
        return positions;

    // prefix[i] показывает, сколько первых букв образца совпало с концом части 0..i.
    vector<int> prefix(m, 0);
    int j = 0;
    for (int i = 1; i < m; i++) {
        while (j > 0 && pattern[i] != pattern[j])
            j = prefix[j - 1];
        if (pattern[i] == pattern[j])
            j++;
        prefix[i] = j;
    }

    j = 0;
    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j])
            j = prefix[j - 1];
        if (text[i] == pattern[j])
            j++;
        if (j == m) {
            positions.push_back(i - m + 1);
            j = prefix[m - 1];
        }
    }
    return positions;
}

// Сдвиги для уже совпавшей правой части образца.
void goodSuffix(const string& pattern, vector<int>& shift) {
    int m = pattern.length();
    vector<int> border(m + 1);
    int i = m;
    int j = m + 1;
    border[i] = j;
    while (i > 0) {
        while (j <= m && pattern[i - 1] != pattern[j - 1]) {
            if (shift[j] == 0)
                shift[j] = j - i;
            j = border[j];
        }
        i--;
        j--;
        border[i] = j;
    }

    // Если целого суффикса слева нет, совмещаем его конец с началом образца.
    j = border[0];
    for (i = 0; i <= m; i++) {
        if (shift[i] == 0)
            shift[i] = j;
        if (i == j)
            j = border[j];
    }
}

vector<int> boyerMoore(const string& text, const string& pattern) {
    vector<int> positions;
    int n = text.length();
    int m = pattern.length();
    if (m == 0 || m > n)
        return positions;

    // Для каждого символа запоминаем его последнюю позицию в образце.
    int last[256];
    for (int i = 0; i < 256; i++)
        last[i] = -1;
    for (int i = 0; i < m; i++)
        last[(unsigned char)pattern[i]] = i;

    vector<int> shift(m + 1, 0);
    goodSuffix(pattern, shift);
    int i = 0;
    while (i <= n - m) {
        int j = m - 1;
        while (j >= 0 && text[i + j] == pattern[j])
            j--;
        if (j < 0) {
            positions.push_back(i);
            i += shift[0];
        } else {
            int step = j - last[(unsigned char)text[i + j]];
            if (step < shift[j + 1])
                step = shift[j + 1];
            i += step;
        }
    }
    return positions;
}

void showPositions(const vector<int>& positions) {
    if (positions.size() == 0)
        cout << "нет совпадений";
    for (int i = 0; i < (int)positions.size(); i++)
        cout << positions[i] << ' ';
    cout << '\n';
}

long long timeNow() {
    return chrono::duration_cast<chrono::nanoseconds>(
        chrono::steady_clock::now().time_since_epoch()).count();
}

void compareSearch(const string& text, const string& pattern, bool show) {
    const int runs = 1000;
    vector<int> a, b, c;
    long long start = timeNow();
    for (int i = 0; i < runs; i++)
        a = linearSearch(text, pattern);
    long long t1 = timeNow() - start;

    start = timeNow();
    for (int i = 0; i < runs; i++)
        b = kmp(text, pattern);
    long long t2 = timeNow() - start;

    start = timeNow();
    for (int i = 0; i < runs; i++)
        c = boyerMoore(text, pattern);
    long long t3 = timeNow() - start;

    if (show) {
        cout << "Позиции с нуля, с учётом регистра:\n";
        cout << "Линейный: ";
        showPositions(a);
        cout << "КМП: ";
        showPositions(b);
        cout << "Бойер-Мур: ";
        showPositions(c);
        cout << "    n |     m | Найдено |  Линейный |      КМП |  Бойер-Мур  Позиции\n";
    }
    cout << setw(5) << text.length() << " | " << setw(5) << pattern.length()
         << " | " << setw(7) << a.size() << " | " << setw(9) << t1 / runs
         << " | " << setw(8) << t2 / runs << " | " << setw(10) << t3 / runs;
    if (a == b && b == c)
        cout << "  совпадают\n";
    else
        cout << "  различаются\n";
}

void measurements() {
    string text;
    string patterns[3] = {"an", "banana", "banana bandana"};
    int lengths[3] = {128, 512, 2048};
    cout << "n - длина текста, m - длина образца. Среднее за 1000 запусков, нс\n";
    cout << "    n |     m | Найдено |  Линейный |      КМП |  Бойер-Мур  Позиции\n";
    for (int i = 0; i < 3; i++) {
        while ((int)text.length() < lengths[i])
            text += "banana bandana. ";
        for (int j = 0; j < 3; j++)
            compareSearch(text, patterns[j], false);
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    string words[50], text, edited, choice, pattern;
    int n = 0;
    while (true) {
        if (!readText(text))
            return 0;
        text = normalizeInput(text);
        if (!prepare(text, words, n, edited))
            continue;

        cout << "Исходный текст: " << text << '\n';
        cout << "После редактирования: " << edited << '\n';
        while (true) {
            cout << "1. Выборка слов\n2. Преобразование слов\n"
                 << "3. Поиск подстроки\n4. Сравнение времени\n"
                 << "5. Удаление дубликатов\n6. Новый текст\n0. Выход\nВыбор: ";
            if (!getline(cin, choice))
                return 0;
            if (choice.length() != 1)
                continue;
            if (choice[0] == '0')
                return 0;
            if (choice[0] == '6')
                break;
            switch (choice[0]) {
                case '1':
                    selectWords(words, n);
                    break;
                case '2':
                    transformWords(words, n);
                    break;
                case '3':
                    cout << "Подстрока для поиска в исходном тексте: ";
                    getline(cin, pattern);
                    pattern = normalizeInput(pattern);
                    if (pattern.length() == 0) {
                        cout << "Введите непустую подстроку.\n";
                        break;
                    }
                    cout << "n - длина текста, m - длина образца. Среднее за 1000 запусков, нс\n";
                    compareSearch(text, pattern, true);
                    break;
                case '4':
                    measurements();
                    break;
                case '5':
                    uniqueWords(words, n);
                    break;
                default:
                    cout << "Введите номер пункта от 0 до 6.\n";
            }
        }
    }
}
