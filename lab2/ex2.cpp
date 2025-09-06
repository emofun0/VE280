#include <cstdlib>
#include <iostream>

using namespace std;

typedef struct {
    char name[16];
    int ChineseScore, MathScore, EnglishScore;
} Student;

int compare(const void* p1, const void* p2) {
    auto *a = (Student*) p1; auto *b = (Student*) p2;
    return (b->ChineseScore + b->MathScore + b->EnglishScore -
            a->ChineseScore - a->MathScore - a->EnglishScore);
}

int main() {
    int list_size; cin >> list_size;
    Student list[list_size]; for (int i = 0; i < list_size; i++) {
        cin >> list[i].name;
        cin >> list[i].ChineseScore;
        cin >> list[i].MathScore;
        cin >> list[i].EnglishScore;
    }

    qsort(list, list_size, sizeof(Student), compare);

    for (int i = 0; i < list_size; i++) {
        cout << list[i].name << " " << list[i].ChineseScore << " " <<
            list[i].MathScore << " " << list[i].EnglishScore << endl;
    }
    return 0;
}