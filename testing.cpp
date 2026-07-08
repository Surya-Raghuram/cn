#include <iostream>
using namespace std;

class Student {
public:
    char *name;

    Student(char *n) {
        name = new char[100];
        strcpy(name, n);
    }
};

int main() {
    Student *s = new Student((char *)"Alice");

    int *arr = new int[100000];

    cout << s->name << endl;

    return 0;
}
