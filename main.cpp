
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

// ============================================================================
// MODULE 1: AIRCRAFT AND CREW REGISTRY (Hash Table + Linked Lists) [MARYAM]
// ============================================================================
class flighthash {
private:
    static const int tablesize = 101; word keys[tablesize]; flight* values[tablesize];
    int slotstate[tablesize], itemcount, collisioncount, longestprobe;
    int hashfunction(word key) {
        int hashvalue = 0;
        for (int i = 0; i < (int)key.length(); i++)
            hashvalue = (hashvalue * 31 + (unsigned char)key[i]) % tablesize;
        return hashvalue;
    }
public:
    flighthash() { clear(); }
    void clear() {
        for (int i = 0; i < tablesize; i++) {
            keys[i] = ""; values[i] = nullptr; slotstate[i] = 0;
        }
        itemcount = 0; collisioncount = 0; longestprobe = 0;
    }
    bool insert(word callsign, flight* data) {
        if (itemcount >= tablesize || find(callsign) != nullptr) return false;
        int index = hashfunction(callsign); int probes = 0;
        while (slotstate[index] == 1) {
            index = (index + 1) % tablesize; probes++; collisioncount++;
        }
        keys[index] = callsign; values[index] = data; slotstate[index] = 1; itemcount++;
        if (probes > longestprobe) longestprobe = probes;
        return true;
    }
    flight* find(word callsign) {
        int index = hashfunction(callsign); int checked = 0;
        while (slotstate[index] != 0 && checked < tablesize) {
            if (slotstate[index] == 1 && keys[index] == callsign) return values[index];
            index = (index + 1) % tablesize; checked++;
        }
        return nullptr;
    }
    bool remove(word callsign) {
        int index = hashfunction(callsign); int checked = 0;
        while (slotstate[index] != 0 && checked < tablesize) {
            if (slotstate[index] == 1 && keys[index] == callsign) {
                slotstate[index] = 2; keys[index] = ""; values[index] = nullptr; itemcount--;
                return true;
            }
            index = (index + 1) % tablesize; checked++;
        }
        return false;
    }
    void displaystats() {
        cout << "\n----- Hash Table Statistics -----\n"; cout << "Table size         : " << tablesize << "\n";
        cout << "Stored flights     : " << itemcount << "\n";
        cout << "Load factor        : " << (double)itemcount / tablesize << "\n";
        cout << "Total collisions   : " << collisioncount << "\n";
        cout << "Longest probe chain: " << longestprobe << "\n";
    }
};

struct flightnode {
    flight* data; flightnode* next;
    flightnode() : data(nullptr), next(nullptr) {}
};

struct crewnode {
    crew data; crewnode* next;
    crewnode() : next(nullptr) {}
};

class registration {
private:
    flightnode* head; flightnode* tail; int flightcount; crewnode* crewhead; crewnode* crewtail;
    int crewcount;
public:
    flighthash hashtable;
    registration() {
        head = nullptr; tail = nullptr; crewhead = nullptr; crewtail = nullptr; flightcount = 0;
        crewcount = 0;
    }
    ~registration() { clearall(); }
    void clearall() {
        while (head != nullptr) {
            flightnode* temp = head; head = head->next; delete temp->data; delete temp;
        }
        tail = nullptr; flightcount = 0;
        while (crewhead != nullptr) {
            crewnode* temp = crewhead; crewhead = crewhead->next; delete temp;
        }
        crewtail = nullptr; crewcount = 0; hashtable.clear();
    }
    bool addflight(flight* data) {
        if (hashtable.find(data->callsign) != nullptr) {
            cout << "Error: callsign " << data->callsign << " already exists.\n";
            return false;
        }
        flightnode* node = new flightnode; node->data = data; node->next = nullptr;
        if (head == nullptr) {
            head = node; tail = node;
        }
        else {
            tail->next = node; tail = node;
        }
        flightcount++; hashtable.insert(data->callsign, data);
        return true;
    }
    flight* removeflight(word callsign) {
        flightnode* previous = nullptr; flightnode* current = head;
        while (current != nullptr && current->data->callsign != callsign) {
            previous = current; current = current->next;
        }
        if (current == nullptr) return nullptr;
        if (previous == nullptr)
            head = current->next;
        else
            previous->next = current->next;
        if (current == tail) tail = previous;
        flight* data = current->data; delete current; flightcount--; hashtable.remove(callsign);
        return data;
    }
    void updateallflights() {
        flightnode* current = head;
        while (current != nullptr) {
            current->data->fuel--; current = current->next;
        }
    }
    void displayallflights() {
        cout << "\n========================== FLIGHT REGISTRY ==========================\n";
        if (head == nullptr) {
            cout << "No active flights.\n";
            return;
        }
        cout << padtext("Callsign", 9) << padtext("Type", 16) << padtext("Airline", 10) << padtext("Pax", 5)
            << padtext("Fuel", 5) << padtext("Sector", 22) << padtext("Runway", 10)
            << padtext("Priority", 11) << "Pilot\n";
        flightnode* current = head;
        while (current != nullptr) {
            flight* f = current->data;
            cout << padtext(f->callsign, 9) << padtext(f->type, 16) << padtext(f->airline, 10)
                << padtext(inttotext(f->passengers), 5) << padtext(inttotext(f->fuel), 5)
                << padtext(f->sector, 22) << padtext(f->runway, 10)
                << padtext(inttotext(f->priority) + "-" + priorityname(f->priority), 11) << f->pilot << "\n";
            current = current->next;
        }
        cout << "Total active flights: " << flightcount << "\n";
    }
    void addcrew(crew data) {
        crewnode* node = new crewnode; node->data = data; node->next = nullptr;
        if (crewhead == nullptr) {
            crewhead = node; crewtail = node;
        }
        else {
            crewtail->next = node; crewtail = node;
        }
        crewcount++;
    }
    void displayallcrew() {
        cout << "\n======================== CREW MEMBERS ========================\n";
        if (crewhead == nullptr) {
            cout << "No crew records.\n";
            return;
        }
        cout << padtext("ID", 8) << padtext("Name", 26) << padtext("Role", 12) << "Callsign\n";
        crewnode* current = crewhead;
        while (current != nullptr) {
            cout << padtext(current->data.id, 8) << padtext(current->data.name, 26)
                << padtext(current->data.role, 12) << current->data.call << "\n";
            current = current->next;
        }
        cout << "Total crew: " << crewcount << "\n";
    }
    void displaycrewof(word callsign) {
        crewnode* current = crewhead; bool any = false;
        while (current != nullptr) {
            if (current->data.call == callsign) {
                cout << "   " << current->data.role << ": " << current->data.name << " (" << current->data.id
                    << ")\n";
                any = true;
            }
            current = current->next;
        }
        if (!any) cout << "   No crew assigned.\n";
    }
    bool crewexists(word id) {
        crewnode* current = crewhead;
        while (current != nullptr) {
            if (current->data.id == id) return true;
            current = current->next;
        }
        return false;
    }
    word randompilot() {
        int pilots = 0; crewnode* current = crewhead;
        while (current != nullptr) {
            if (current->data.role == "Pilot") pilots++;
            current = current->next;
        }
        if (pilots == 0) return "Unknown Pilot";
        int pick = rand() % pilots; current = crewhead;
        while (current != nullptr) {
            if (current->data.role == "Pilot") {
                if (pick == 0) return current->data.name;
                pick--;
            }
            current = current->next;
        }
        return "Unknown Pilot";
    }
    flightnode* gethead() { return head; }
    int getcount() { return flightcount; }
};

// ============================================================================
// MODULE 2: LANDING & EMERGENCY DISPATCH (FIFO Queue + Min-Heap)   [MARYAM]
// ============================================================================
struct queuenode {
    flight* data; queuenode* next;
    queuenode() : data(nullptr), next(nullptr) {}
};

class emergencylanding {
private:
    queuenode* frontnode; queuenode* rearnode; int queuecount; flight** heap; int heapsize, heapcapacity;
    bool comesfirst(flight* a, flight* b) {
        if (a->priority != b->priority) return a->priority < b->priority;
        return a->arrival < b->arrival;
    }
    void swapitems(int i, int j) {
        flight* temp = heap[i]; heap[i] = heap[j]; heap[j] = temp;
    }
    void heapifyup(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (comesfirst(heap[index], heap[parent])) {
                swapitems(index, parent); index = parent;
            }
            else
                break;
        }
    }
    void heapifydown(int index) {
        while (true) {
            int left = 2 * index + 1, right = 2 * index + 2, smallest = index;
            if (left < heapsize && comesfirst(heap[left], heap[smallest])) smallest = left;
            if (right < heapsize && comesfirst(heap[right], heap[smallest])) smallest = right;
            if (smallest == index) break;
            swapitems(index, smallest); index = smallest;
        }
    }
    void growheap() {
        int newcapacity = heapcapacity * 2; flight** bigger = new flight * [newcapacity];
        for (int i = 0; i < heapsize; i++) bigger[i] = heap[i];
        delete[] heap; heap = bigger; heapcapacity = newcapacity;
    }
public:
    emergencylanding() {
        frontnode = nullptr; rearnode = nullptr; queuecount = 0; heapcapacity = 10; heapsize = 0;
        heap = new flight * [heapcapacity];
    }
    ~emergencylanding() {
        clearall(); delete[] heap;
    }
    void clearall() {
        while (!isemptynormal()) dequeuenormal();
        heapsize = 0;
    }
    void enqueuenormal(flight* data) {
        queuenode* node = new queuenode; node->data = data; node->next = nullptr;
        if (rearnode == nullptr) {
            frontnode = node; rearnode = node;
        }
        else {
            rearnode->next = node; rearnode = node;
        }
        queuecount++;
    }
    flight* dequeuenormal() {
        if (frontnode == nullptr) return nullptr;
        queuenode* temp = frontnode; flight* data = temp->data; frontnode = frontnode->next;
        if (frontnode == nullptr) rearnode = nullptr;
        delete temp; queuecount--;
        return data;
    }
    flight* frontnormal() {
        if (frontnode == nullptr) return nullptr;
        return frontnode->data;
    }
    bool isemptynormal() { return frontnode == nullptr; }
    void displaynormalqueue() {
        cout << "\n--- Normal Landing Queue (FIFO) ---\n";
        if (frontnode == nullptr) {
            cout << "Queue is empty.\n";
            return;
        }
        queuenode* current = frontnode; int position = 1;
        while (current != nullptr) {
            cout << position << ". " << padtext(current->data->callsign, 9) << " fuel " << current->data->fuel
                << "  at " << current->data->sector << "  -> " << current->data->runway << "\n";
            current = current->next; position++;
        }
    }
    void insertemergency(flight* data) {
        if (heapsize == heapcapacity) growheap();
        heap[heapsize] = data; heapsize++; heapifyup(heapsize - 1);
    }
    flight* extractmin() {
        if (heapsize == 0) return nullptr;
        flight* top = heap[0]; heap[0] = heap[heapsize - 1]; heapsize--;
        if (heapsize > 0) heapifydown(0);
        return top;
    }
    flight* peekmin() {
        if (heapsize == 0) return nullptr;
        return heap[0];
    }
    bool isemptyheap() { return heapsize == 0; }
    void displayheap() {
        cout << "\n--- Emergency Heap (most urgent first in array index 0) ---\n";
        if (heapsize == 0) {
            cout << "No pending emergencies.\n";
            return;
        }
        for (int i = 0; i < heapsize; i++) {
            cout << "[" << i << "] " << padtext(heap[i]->callsign, 9)
                << padtext(priorityname(heap[i]->priority), 11) << " arrived tick " << heap[i]->arrival
                << "  at " << heap[i]->sector << "\n";
        }
        cout << "Next emergency (peekMin): " << heap[0]->callsign << "\n";
    }
    int getheapsize() { return heapsize; }
    int getqueuesize() { return queuecount; }
    void dispatch(flight* data) {
        if (data->priority == 9)
            enqueuenormal(data);
        else
            insertemergency(data);
    }
    flight* processnext() {
        if (!isemptynormal()) return dequeuenormal();
        return extractmin();
    }
    void removeflight(word callsign) {
        queuenode* previous = nullptr; queuenode* current = frontnode;
        while (current != nullptr) {
            if (current->data->callsign == callsign) {
                if (previous == nullptr)
                    frontnode = current->next;
                else
                    previous->next = current->next;
                if (current == rearnode) rearnode = previous;
                delete current; queuecount--;
                break;
            }
            previous = current; current = current->next;
        }
        for (int i = 0; i < heapsize; i++) {
            if (heap[i]->callsign == callsign) {
                heap[i] = heap[heapsize - 1]; heapsize--;
                if (i < heapsize) {
                    heapifydown(i); heapifyup(i);
                }
                break;
            }
        }
    }
};

