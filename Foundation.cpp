
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
using namespace std;

// ============================================================================
// FOUNDATION: CUSTOM STRING CLASS & HELPER UTILITIES  [MEMBER 1: MARYAM]
// ============================================================================
class word {
    char* data; size_t used;
    void assign(const char* s, size_t n) {
        if (n == static_cast<size_t>(-1)) { cerr << "Text too large\n"; exit(EXIT_FAILURE); }
        char* p = new char[n + 1];
        for (size_t i = 0; i < n; i++) p[i] = s[i];
        p[n] = 0; delete[] data; data = p; used = n;
    }
public:
    static const size_t npos = static_cast<size_t>(-1);
    word() : data(new char[1]), used(0) { data[0] = 0; }
    word(const char* s) : data(0), used(0) { assign(s, strlen(s)); }
    word(const word& s) : data(0), used(0) { assign(s.data, s.used); }
    ~word() { delete[] data; }
    word& operator=(const word& s) {
        if (this != &s) assign(s.data, s.used);
        return *this;
    }
    size_t length() const { return used; }
    word(char c) : data(new char[2]), used(1) {
        data[0] = c; data[1] = 0;
    }
    size_t size() const { return used; }
    bool empty() const { return used == 0; }
    const char* cstr() const { return data; }
    char& operator[](size_t i) { return data[i]; }
    char operator[](size_t i) const { return data[i]; }
    word substr(size_t pos, size_t n = npos) const {
        if (pos > used) pos = used;
        if (n > used - pos) n = used - pos;
        word s; s.assign(data + pos, n);
        return s;
    }
    size_t find(char c, size_t pos = 0) const {
        for (size_t i = pos; i < used; i++)
            if (data[i] == c) return i;
        return npos;
    }
    size_t find(const word& s, size_t pos = 0) const {
        if (pos > used || s.used > used - pos) return npos;
        for (size_t i = pos; i <= used - s.used; i++) {
            size_t j = 0;
            while (j < s.used && data[i + j] == s.data[j]) j++;
            if (j == s.used) return i;
        }
        return npos;
    }
    void erase(size_t pos, size_t n = npos) {
        if (pos >= used) return;
        if (n > used - pos) n = used - pos;
        for (size_t i = pos; i + n <= used; i++) data[i] = data[i + n];
        used -= n;
    }
    word& operator+=(const word& s) { append(s.data, s.used); return *this; }
    void append(const char* s, size_t count) {
        const size_t maximum = static_cast<size_t>(-1);
        if (used == maximum || count > maximum - used - 1) {
            cerr << "Text too large\n"; exit(EXIT_FAILURE);
        }
        size_t n = used + count;
        char* p = new char[n + 1];
        memcpy(p, data, used);
        memcpy(p + used, s, count);
        p[n] = 0; delete[] data; data = p; used = n;
    }
    friend bool operator==(const word& a, const word& b) {
        if (a.used != b.used) return false;
        for (size_t i = 0; i < a.used; i++)
            if (a.data[i] != b.data[i]) return false;
        return true;
    }
    friend bool operator!=(const word& a, const word& b) { return !(a == b); }
    friend bool operator<(const word& a, const word& b) {
        size_t n = a.used < b.used ? a.used : b.used;
        for (size_t i = 0; i < n; i++)
            if (a.data[i] != b.data[i])
                return static_cast<unsigned char>(a.data[i]) < static_cast<unsigned char>(b.data[i]);
        return a.used < b.used;
    }
    friend bool operator>(const word& a, const word& b) { return b < a; }
    friend word operator+(word a, const word& b) {
        a += b;
        return a;
    }
    friend ostream& operator<<(ostream& out, const word& s) { return out << s.data; }
};

istream& getline(istream& in, word& s) {
    s = ""; char buffer[512] = {}; size_t n = 0; char c = 0; bool any = false;
    while (in.get(c)) {
        any = true;
        if (c == '\n') break;
        buffer[n++] = c;
        if (n == sizeof(buffer)) {
            s.append(buffer, n); n = 0;
        }
    }
    if (n) s.append(buffer, n);
    if (any && in.eof()) in.clear(in.rdstate() & ~ios::failbit);
    return in;
}

struct flight {
    word callsign, type, airline, origin, destination; int passengers, fuel; word sector, runway;
    int arrival, priority; word pilot, status; int alerttick, window; word actor;
    int cyberfrom, cyberto, cyberweight; bool corridordisabled;
    flight() {
        passengers = 0; fuel = 0; arrival = 0; priority = 9; status = "active"; alerttick = 0; window = 8;
        cyberfrom = -1; cyberto = -1; cyberweight = 0; corridordisabled = false;
    }
};

struct crew {
    word id, name, role, call;
};

word priorityname(int p) {
    const char* names[] = { "Unknown", "War",     "Hijack",  "Cyber",      "Missing",
                           "Fuel",    "Medical", "Weather", "Mechanical", "Normal" };
    return p >= 1 && p <= 9 ? names[p] : names[0];
}

int defaultwindow(int p) {
    const int windows[] = { 8, 2, 3, 2, 8, 5, 4, 4, 5, 8 };
    return p >= 1 && p <= 9 ? windows[p] : 8;
}

word inttotext(int value) {
    if (value == 0) return "0";
    bool negative = false;
    if (value < 0) {
        negative = true; value = -value;
    }
    word result = "";
    while (value > 0) {
        char digit = (char)('0' + value % 10); result = digit + result; value = value / 10;
    }
    if (negative) result = "-" + result;
    return result;
}

int texttoint(word text, bool& ok) {
    ok = false; int i = 0, result = 0; bool negative = false;
    while (i < (int)text.length() && text[i] == ' ') i++;
    if (i < (int)text.length() && text[i] == '-') {
        negative = true; i++;
    }
    int digits = 0;
    while (i < (int)text.length() && text[i] >= '0' && text[i] <= '9') {
        result = result * 10 + (text[i] - '0'); i++; digits++;
    }
    while (i < (int)text.length() && (text[i] == ' ' || text[i] == '\r')) i++;
    if (digits == 0 || i != (int)text.length() || digits > 9) return 0;
    ok = true;
    if (negative) result = -result;
    return result;
}

word trimtext(word text) {
    int start = 0; int end = (int)text.length() - 1;
    while (start <= end && (text[start] == ' ' || text[start] == '\t' || text[start] == '\r')) start++;
    while (end >= start && (text[end] == ' ' || text[end] == '\t' || text[end] == '\r')) end--;
    if (start > end) return "";
    return text.substr(start, end - start + 1);
}

word touppertext(word text) {
    for (int i = 0; i < (int)text.length(); i++)
        if (text[i] >= 'a' && text[i] <= 'z') text[i] = (char)(text[i] - 'a' + 'A');
    return text;
}

bool startswith(word text, word prefix) {
    if (prefix.length() > text.length()) return false;
    return text.substr(0, prefix.length()) == prefix;
}

word readline(word prompt) {
    cout << prompt; word line;
    if (!getline(cin, line)) {
        cout << "\nInput ended. Closing MayDay-404.\n"; exit(0);
    }
    if (line.length() >= 3 && (unsigned char)line[0] == 0xEF && (unsigned char)line[1] == 0xBB &&
        (unsigned char)line[2] == 0xBF)
        line = line.substr(3);
    return trimtext(line);
}

int readint(word prompt) {
    word line = readline(prompt); bool ok = false; int value = texttoint(line, ok);
    if (!ok) return -1;
    return value;
}

int splitline(word line, word parts[], int maxparts) {
    int count = 0; word current = "";
    for (int i = 0; i < (int)line.length(); i++) {
        if (line[i] == '|') {
            if (count < maxparts) parts[count] = trimtext(current);
            count++; current = "";
        }
        else {
            current += line[i];
        }
    }
    if (count < maxparts) parts[count] = trimtext(current);
    count++;
    if (count > maxparts) count = maxparts;
    return count;
}

word padtext(word text, int width) {
    if ((int)text.length() > width) return text.substr(0, width);
    while ((int)text.length() < width) text += " ";
    return text;
}




