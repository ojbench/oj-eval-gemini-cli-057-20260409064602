#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;

struct Student {
    string id;
    string name;
    int grade;
    int add_id;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    vector<Student> students;
    unordered_map<string, int> id_map;
    unordered_map<string, int> name_map;
    int add_counter = 0;

    int cmd;
    while (cin >> cmd) {
        if (cmd == 1) {
            string id, name;
            int grade;
            cin >> id >> name >> grade;
            if (id_map.find(id) != id_map.end()) {
                cout << "FAILED\n";
            } else {
                Student s = {id, name, grade, add_counter++};
                students.push_back(s);
                id_map[id] = students.size() - 1;
                name_map[name] = students.size() - 1;
                cout << "SUCCESS\n";
            }
        } else if (cmd == 2) {
            for (const auto& s : students) {
                cout << s.id << " " << s.name << " " << s.grade << "\n";
            }
        } else if (cmd == 3) {
            string id;
            cin >> id;
            int idx = id_map[id];
            cout << students[idx].id << " " << students[idx].name << " " << students[idx].grade << "\n";
        } else if (cmd == 4) {
            string name;
            cin >> name;
            int idx = name_map[name];
            cout << students[idx].id << " " << students[idx].name << " " << students[idx].grade << "\n";
        } else if (cmd == 5) {
            vector<int> indices(students.size());
            for (size_t i = 0; i < students.size(); ++i) indices[i] = i;
            sort(indices.begin(), indices.end(), [&](int a, int b) {
                return students[a].id < students[b].id;
            });
            for (int idx : indices) {
                cout << students[idx].id << " " << students[idx].name << " " << students[idx].grade << "\n";
            }
        } else if (cmd == 6) {
            vector<int> indices(students.size());
            for (size_t i = 0; i < students.size(); ++i) indices[i] = i;
            sort(indices.begin(), indices.end(), [&](int a, int b) {
                if (students[a].grade != students[b].grade) {
                    return students[a].grade > students[b].grade;
                }
                return students[a].add_id < students[b].add_id;
            });
            for (int idx : indices) {
                cout << students[idx].id << " " << students[idx].name << " " << students[idx].grade << "\n";
            }
        } else if (cmd == 7) {
            cout << "END\n";
            break;
        }
    }

    return 0;
}