
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <cmath>

using namespace std;

struct Student {
    string name;
    string gender_str;
    int class_id;
    int scores[9];
    int avg_score;
    int rank;

    void calc_avg() {
        int sum = 0;
        for (int i = 0; i < 9; ++i) sum += scores[i];
        avg_score = sum / 9;
    }
};

vector<Student> students;
unordered_map<string, int> name_to_idx;
vector<int> ranking;
bool started = false;

bool compareStudents(int a_idx, int b_idx) {
    const Student& a = students[a_idx];
    const Student& b = students[b_idx];
    if (a.avg_score != b.avg_score) return a.avg_score > b.avg_score;
    for (int i = 0; i < 9; ++i) {
        if (a.scores[i] != b.scores[i]) return a.scores[i] > b.scores[i];
    }
    return a.name < b.name;
}

void flush_ranking() {
    sort(ranking.begin(), ranking.end(), compareStudents);
    for (int i = 0; i < ranking.size(); ++i) {
        students[ranking[i]].rank = i + 1;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string cmd;
    while (cin >> cmd) {
        if (cmd == "ADD") {
            string name;
            cin >> name;
            if (started) {
                char gender;
                int class_id;
                int s[9];
                cin >> gender >> class_id;
                for (int i = 0; i < 9; ++i) cin >> s[i];
                cout << "[Error]Cannot add student now.\n";
            } else {
                char gender;
                int class_id;
                int s[9];
                cin >> gender >> class_id;
                for (int i = 0; i < 9; ++i) cin >> s[i];
                if (name_to_idx.count(name)) {
                    cout << "[Error]Add failed.\n";
                } else {
                    Student st;
                    st.name = name;
                    st.gender_str = (gender == 'M' ? "male" : "female");
                    st.class_id = class_id;
                    for (int i = 0; i < 9; ++i) st.scores[i] = s[i];
                    st.calc_avg();
                    name_to_idx[name] = students.size();
                    ranking.push_back(students.size());
                    students.push_back(st);
                }
            }
        } else if (cmd == "START") {
            started = true;
            flush_ranking();
        } else if (cmd == "UPDATE") {
            string name;
            int code, score;
            cin >> name >> code >> score;
            if (name_to_idx.count(name)) {
                int idx = name_to_idx[name];
                students[idx].scores[code] = score;
                students[idx].calc_avg();
            } else {
                cout << "[Error]Update failed.\n";
            }
        } else if (cmd == "FLUSH") {
            flush_ranking();
        } else if (cmd == "PRINTLIST") {
            for (int idx : ranking) {
                const Student& st = students[idx];
                cout << st.rank << " " << st.name << " " << st.gender_str << " " << st.class_id << " " << st.avg_score << "\n";
            }
        } else if (cmd == "QUERY") {
            string name;
            cin >> name;
            if (name_to_idx.count(name)) {
                cout << "STUDENT " << name << " NOW AT RANKING " << students[name_to_idx[name]].rank << "\n";
            } else {
                cout << "[Error]Query failed.\n";
            }
        } else if (cmd == "END") {
            break;
        }
    }

    return 0;
}
