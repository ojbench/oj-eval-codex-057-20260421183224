#include <bits/stdc++.h>
using namespace std;

struct Student {
    string id;
    string name;
    int score;
    int idx; // insertion order
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Student> students;
    unordered_set<string> id_set;
    id_set.reserve(10007);

    string line;
    while (true) {
        if (!getline(cin, line)) break;
        if (line.empty()) continue;

        stringstream ss(line);
        int cmd;
        if (!(ss >> cmd)) continue;

        if (cmd == 1) {
            string id, name;
            int score;
            ss >> id >> name >> score;
            if (!ss.fail() && !id.empty() && !name.empty()) {
                if (id_set.find(id) == id_set.end()) {
                    Student s{ id, name, score, (int)students.size() };
                    students.push_back(s);
                    id_set.insert(id);
                    cout << "SUCCESS\n";
                } else {
                    cout << "FAILED\n";
                }
            }
        } else if (cmd == 2) {
            for (const auto &s : students) {
                cout << s.id << ' ' << s.name << ' ' << s.score << "\n";
            }
        } else if (cmd == 3) {
            string id;
            ss >> id;
            for (const auto &s : students) {
                if (s.id == id) {
                    cout << s.id << ' ' << s.name << ' ' << s.score << "\n";
                    break;
                }
            }
        } else if (cmd == 4) {
            string name;
            ss >> name;
            for (const auto &s : students) {
                if (s.name == name) {
                    cout << s.id << ' ' << s.name << ' ' << s.score << "\n";
                    break;
                }
            }
        } else if (cmd == 5) {
            vector<const Student*> ptrs;
            ptrs.reserve(students.size());
            for (const auto &s : students) ptrs.push_back(&s);
            stable_sort(ptrs.begin(), ptrs.end(), [](const Student* a, const Student* b){
                return a->id < b->id;
            });
            for (auto p : ptrs) {
                cout << p->id << ' ' << p->name << ' ' << p->score << "\n";
            }
        } else if (cmd == 6) {
            vector<const Student*> ptrs;
            ptrs.reserve(students.size());
            for (const auto &s : students) ptrs.push_back(&s);
            stable_sort(ptrs.begin(), ptrs.end(), [](const Student* a, const Student* b){
                if (a->score != b->score) return a->score > b->score;
                return a->idx < b->idx; // preserve insertion order on ties
            });
            for (auto p : ptrs) {
                cout << p->id << ' ' << p->name << ' ' << p->score << "\n";
            }
        } else if (cmd == 7) {
            cout << "END\n";
            break;
        }
    }
    return 0;
}
