#include <bits/stdc++.h>
using namespace std;
using namespace chrono;

vector<int> naiveSearch(const string& text, const string& pattern) {
    vector<int> result;
    int n = text.size(), m = pattern.size();
    for (int i = 0; i + m <= n; i++)
        if (text.compare(i, m, pattern) == 0)
            result.push_back(i);
    return result;
}

vector<int> kmpSearch(const string& text, const string& pattern) {
    int n = text.size(), m = pattern.size();
    vector<int> lps(m, 0);
    for (int i = 1, len = 0; i < m; ) {
        if (pattern[i] == pattern[len]) lps[i++] = ++len;
        else if (len) len = lps[len - 1];
        else lps[i++] = 0;
    }
    vector<int> result;
    for (int i = 0, j = 0; i < n; ) {
        if (text[i] == pattern[j]) {
            i++; j++;
            if (j == m) {
                result.push_back(i - j);
                j = lps[j - 1];
            }
        } else if (j) j = lps[j - 1];
        else i++;
    }
    return result;
}

vector<int> bmhSearch(const string& text, const string& pattern) {
    int n = text.size(), m = pattern.size();
    unordered_map<unsigned char, int> shift;
    for (int i = 0; i < m - 1; i++)
        shift[(unsigned char)pattern[i]] = m - 1 - i;

    vector<int> result;
    int i = 0;
    while (i + m <= n) {
        if (text.compare(i, m, pattern) == 0)
            result.push_back(i);
        unsigned char last = text[i + m - 1];
        i += shift.count(last) ? shift[last] : m;
    }
    return result;
}

struct Node {
    unordered_map<unsigned char, int> next;
    int link = 0;
    int out = 0;
};

int ahoCorasick(const string& text, const vector<string>& patterns) {
    vector<Node> trie(1);
    for (auto& p : patterns) {
        int v = 0;
        for (unsigned char c : p) {
            if (!trie[v].next.count(c)) {
                trie[v].next[c] = trie.size();
                trie.emplace_back();
            }
            v = trie[v].next[c];
        }
        trie[v].out++;
    }

    queue<int> q;
    for (auto& [c, v] : trie[0].next) {
        trie[v].link = 0;
        q.push(v);
    }
    while (!q.empty()) {
        int v = q.front(); q.pop();
        trie[v].out += trie[trie[v].link].out;
        for (auto& [c, u] : trie[v].next) {
            int link = trie[v].link;
            while (link && !trie[link].next.count(c))
                link = trie[link].link;
            trie[u].link = trie[link].next.count(c) ? trie[link].next[c] : 0;
            q.push(u);
        }
    }

    int v = 0, total = 0;
    for (unsigned char c : text) {
        while (v && !trie[v].next.count(c))
            v = trie[v].link;
        v = trie[v].next.count(c) ? trie[v].next[c] : 0;
        total += trie[v].out;
    }
    return total;
}

string makeText(string base, int size) {
    string text;
    while ((int)text.size() < size) text += base;
    text.resize(size);
    return text;
}

template <typename Func>
pair<double, long long> benchmark(Func func) {
    vector<double> times;
    long long count = 0;
    for (int i = 0; i < 7; i++) {
        auto start = high_resolution_clock::now();
        count = func();
        auto end = high_resolution_clock::now();
        times.push_back(duration<double, milli>(end - start).count());
    }
    sort(times.begin(), times.end());
    return {times[3], count};
}

int main() {
    string arabicBase = "العلم نور والجهل ظلام والمعرفة قوة ";
    string englishBase = "knowledge is power and science is light ";

    for (int size : {10000, 100000, 500000}) {
        string arabic = makeText(arabicBase, size);
        string english = makeText(englishBase, size);

        cout << "\nSize: " << size << "\n";

        auto run = [&](string name, auto func) {
            auto ar = benchmark([&] { return (long long)func(arabic, string("العلم")).size(); });
            auto en = benchmark([&] { return (long long)func(english, string("knowledge")).size(); });
            cout << name << " Arabic: " << ar.first << " ms (" << ar.second
                 << ") | English: " << en.first << " ms (" << en.second << ")\n";
        };

        run("Naive", naiveSearch);
        run("KMP", kmpSearch);
        run("BMH", bmhSearch);

        auto ar = benchmark([&] {
            return (long long)ahoCorasick(arabic, {"العلم", "نور", "الجهل", "المعرفة"});
        });
        auto en = benchmark([&] {
            return (long long)ahoCorasick(english, {"knowledge", "power", "science", "light"});
        });
        cout << "Aho-Corasick Arabic: " << ar.first << " ms (" << ar.second
             << ") | English: " << en.first << " ms (" << en.second << ")\n";
    }
    return 0;
}