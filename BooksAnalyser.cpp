#include <iostream> // Для ввода/вывода через консоль (cin, cout)
#include <fstream>  // Для работы с файлами (ifstream, ofstream)
#include <cstring>  // Для работы со строками (char[])
#include <iomanip>  // Для красивого форматирования вывода (setw, left)
#include <locale.h>

using namespace std; // Чтобы не писать std:: перед каждым cout, cin и т.д.

const int MaxBooksCount = 1000; // Максимальное количество книг, которые можем сохранить

struct Book
{
    char Name[11];
    char Author[30];
    float ReadingDate;
    float Mark;
};

Book Books[MaxBooksCount];
int BooksCount = 0;

void LoadBooks(const char* filename)
{
    ifstream fin(filename); // Открываем файл на чтение

    if (!fin)
        return; // Если файл не найден — выходим из функции

    // Чтение данных построчно, пока есть что читать
    while (fin >> Books[BooksCount].Name >> Books[BooksCount].Author >> Books[BooksCount].ReadingDate >> Books[BooksCount].Mark)
    {
        BooksCount++;
    }

    fin.close();
}

void SaveBookToFile(const char* filename, Book e)
{
    ofstream fout(filename, ios::app); // Открываем файл в режиме добавления (append)

    if (!fout)
    {
        cout << "Ошибка при сохранении файла!" << endl;
        return;
    }

    // Записываем дату, категорию и сумму в файл через пробел
    fout << e.Name << " " << e.Author << " " << e.ReadingDate << " " << e.Mark << endl;

    fout.close();
}

void AddBook()
{
    if (BooksCount >= MaxBooksCount)
    {
        cout << "Превышено максимальное количество книг!" << endl;
        return;
    }

    Book newBook;

    cout << "Введите название книги: ";
    cin >> newBook.Name;

    cout << "Введите автора: ";
    cin >> newBook.Author;

    cout << "Введите год прочтения книги: ";
    cin >> newBook.ReadingDate;

    cout << "Введите вашу оценку: ";
    cin >> newBook.Mark;

    Books[BooksCount++] = newBook;
    SaveBookToFile("booksData.txt", newBook);

    cout << "Книга добавлена!\n";
}

void ShowAllBools()
{
    if (BooksCount == 0)
    {
        cout << "Нет данных о книгах.\n";
        return;
    }

    // Заголовок
    cout << "\n--- Прочитанные книги ---\n";
    cout << left << setw(12) << "Название книги"
        << setw(15) << "Автор"
        << setw(15) << "Год прочтения"
        << "Ваша оценка\n";
    cout << "------------------------------\n";

    // Выводим каждую запись
    for (int i = 0; i < BooksCount; i++)
    {
        cout << left << setw(12) << Books[i].Name
            << setw(15) << Books[i].Author
            << setw(15) << Books[i].ReadingDate
            << Books[i].Mark << "\n";
    }
}

void ShowStats()
{
    if (BooksCount == 0)
    {
        cout << "Нет данных для анализа.\n";
        return;
    }

    float sumMark = 0;
    float averageMark = 0;
    float maxMark = Books[0].Mark;
    string nameOfLastMaxMarkBook = "";

    for (int i = 0; i < BooksCount; i++)
    {
        sumMark += Books[i].Mark;

        if (Books[i].Mark >= maxMark)
        {
            maxMark = Books[i].ReadingDate;
            nameOfLastMaxMarkBook = Books[i].Name;
        }
    }

    averageMark = sumMark / BooksCount;

    cout << "\n--- Статистика ---\n";
    cout << "Всего прочитано: " << BooksCount << "\n";
    cout << "Средняя оценка: " << averageMark << "\n";
    cout << "Последняя самая высокооценённая книга: " << nameOfLastMaxMarkBook << "\n";
}

void ShowMenu()
{
    cout << "\n=== Трекер расходов ===\n";
    cout << "1. Добавить книгу\n";
    cout << "2. Показать все книги\n";
    cout << "3. Показать статистику\n";
    cout << "4. Выход\n";
    cout << "Выберите пункт: ";
}

int main()
{
    setlocale(LC_ALL, "Russian");

    LoadBooks("booksData.txt");

    int choice;

    do
    {
        ShowMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            AddBook();
            break;
        case 2:
            ShowAllBools();
            break;
        case 3:
            ShowStats();
            break;
        case 4:
            cout << "Выход из программы.\n";
            break;
        default:
            cout << "Неверный выбор.\n";
        }

    } while (choice != 4);

    return 0;
}
