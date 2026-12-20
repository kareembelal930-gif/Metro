#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// ==========================================
// 1. طبقة التذاكر (OOP: Abstract Class & Polymorphism)
// ==========================================
class Ticket {
protected:
    string fromStation;
    string toStation;
    int stationsCount;
    int zone;
    double price;

public:
    Ticket(const string& from, const string& to, int count, int z)
        : fromStation(from), toStation(to), stationsCount(count), zone(z), price(0.0) {}

    virtual ~Ticket() = default; // مدمر افتراضي ضروري عند الحذف عبر مؤشر Base

    virtual double calculatePrice() = 0; // Pure Virtual Function
    virtual string getType() const = 0;

    double getPrice() const { return price; }
    string getFrom() const { return fromStation; }
    string getTo() const { return toStation; }
    int getStationsCount() const { return stationsCount; }
    int getZone() const { return zone; }

    // تحميل المعامل << (Operator Overloading)
    friend ostream& operator<<(ostream& os, const Ticket& t) {
        os << "[" << t.getType() << "] "
           << t.fromStation << " -> " << t.toStation
           << " | المحطات: " << t.stationsCount
           << " | المنطقة: Zone " << t.zone
           << " | السعر: " << fixed << setprecision(2) << t.price << " ج.م";
        return os;
    }
};

class RegularTicket : public Ticket {
public:
    RegularTicket(const string& from, const string& to, int count, int z)
        : Ticket(from, to, count, z) {
        price = calculatePrice();
    }

    double calculatePrice() override {
        if (zone == 1) return 8.0;
        if (zone == 2) return 10.0;
        return 15.0;
    }

    string getType() const override { return "تذكرة عادية"; }
};

class StudentTicket : public Ticket {
public:
    StudentTicket(const string& from, const string& to, int count, int z)
        : Ticket(from, to, count, z) {
        price = calculatePrice();
    }

    double calculatePrice() override {
        double base = 15.0;
        if (zone == 1) base = 8.0;
        else if (zone == 2) base = 10.0;
        return base * 0.5; // نصف السعر للطلاب
    }

    string getType() const override { return "تذكرة طالب"; }
};

// ==========================================
// 2. صف الانتظار اليدوي (Manual Queue - Linked List)
// ==========================================
struct QNode {
    int data;
    QNode* next;
    QNode(int val) : data(val), next(nullptr) {}
};

class ManualQueue {
private:
    QNode* frontNode;
    QNode* rearNode;

public:
    ManualQueue() : frontNode(nullptr), rearNode(nullptr) {}

    ~ManualQueue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    void enqueue(int val) {
        QNode* newNode = new QNode(val);
        if (rearNode == nullptr) {
            frontNode = rearNode = newNode;
            return;
        }
        rearNode->next = newNode;
        rearNode = newNode;
    }

    int dequeue() {
        if (isEmpty()) return -1;
        QNode* temp = frontNode;
        int val = temp->data;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete temp;
        return val;
    }
};

// ==========================================
// 3. قائمة المجاورة والمحطات (Adjacency List)
// ==========================================
struct AdjNode {
    int stationIndex;
    AdjNode* next;
    AdjNode(int idx, AdjNode* n = nullptr) : stationIndex(idx), next(n) {}
};

struct Station {
    string name;
    int usageCount;
    AdjNode* head;

    Station() : name(""), usageCount(0), head(nullptr) {}
};

// ==========================================
// 4. سجل الرحلات والمحفظة المالية (Wallet & Trip History)
// ==========================================
struct TripRecord {
    string from;
    string to;
    int stationsCount;
    int zone;
    string ticketType;
    double price;
};

class Wallet {
private:
    double balance;
    TripRecord* history;
    int historyCount;
    int historyCapacity;

public:
    Wallet(double initialBalance = 50.0, int capacity = 100)
        : balance(initialBalance), historyCount(0), historyCapacity(capacity) {
        history = new TripRecord[historyCapacity];
    }

    ~Wallet() {
        delete[] history;
    }

    double getBalance() const { return balance; }

    void addFunds(double amount) {
        if (amount <= 0) {
            cout << "خطأ: يجب إدخال مبلغ موجب.\n";
            return;
        }
        balance += amount;
        cout << "تم إضافة " << fixed << setprecision(2) << amount
             << " ج.م. الرصيد الحالي: " << balance << " ج.م\n";
    }

    bool purchaseTicket(const Ticket& t) {
        if (balance < t.getPrice()) {
            cout << "الرصيد غير كافٍ! سعر التذكرة " << t.getPrice()
                 << " ج.م ورصيدك الحالي " << balance << " ج.م.\n";
            return false;
        }
        balance -= t.getPrice();
        if (historyCount < historyCapacity) {
            history[historyCount++] = {
                t.getFrom(), t.getTo(), t.getStationsCount(),
                t.getZone(), t.getType(), t.getPrice()
            };
        }
        cout << "تم شراء التذكرة بنجاح!\n" << t << "\n";
        cout << "الرصيد المتبقي: " << fixed << setprecision(2) << balance << " ج.م\n";
        return true;
    }

    void printHistory() const {
        if (historyCount == 0) {
            cout << "لا توجد رحلات مسجلة بعد.\n";
            return;
        }
        cout << "\n--- سجل الرحلات المكتملة (" << historyCount << ") ---\n";
        for (int i = 0; i < historyCount; ++i) {
            cout << i + 1 << ". [" << history[i].ticketType << "] "
                 << history[i].from << " -> " << history[i].to
                 << " | " << history[i].stationsCount << " محطات"
                 << " | Zone " << history[i].zone
                 << " | " << fixed << setprecision(2) << history[i].price << " ج.م\n";
        }
    }
};

// ==========================================
// 5. شبكة المترو (Graph + BFS + Recursion + Sort)
// ==========================================
class MetroNetwork {
private:
    static const int MAX_STATIONS = 50;
    Station stations[MAX_STATIONS];
    int stationCount;

    // دالة تكرارية (Recursion) لطباعة أقصر مسار من البداية إلى النهاية
    void printPathRecursive(int current, int parent[]) const {
        if (current == -1) return;
        printPathRecursive(parent[current], parent);
        if (parent[current] != -1) cout << " -> ";
        cout << stations[current].name;
    }

    void clearGraph() {
        for (int i = 0; i < stationCount; ++i) {
            AdjNode* curr = stations[i].head;
            while (curr != nullptr) {
                AdjNode* nextNode = curr->next;
                delete curr;
                curr = nextNode;
            }
            stations[i].head = nullptr;
        }
    }

public:
    MetroNetwork() : stationCount(0) {}

    ~MetroNetwork() {
        clearGraph();
    }

    int getStationCount() const { return stationCount; }

    // بحث خطي (Linear Search) عن محطة بالاسم
    int findStationIndex(const string& name) const {
        for (int i = 0; i < stationCount; ++i) {
            if (stations[i].name == name) return i;
        }
        return -1;
    }

    bool addStation(const string& name) {
        if (stationCount >= MAX_STATIONS) {
            cout << "وصلت الشبكة للحد الأقصى من المحطات.\n";
            return false;
        }
        if (findStationIndex(name) != -1) {
            cout << "المحطة موجودة بالفعل.\n";
            return false;
        }
        stations[stationCount].name = name;
        stations[stationCount].usageCount = 0;
        stations[stationCount].head = nullptr;
        stationCount++;
        return true;
    }

    bool edgeExists(int u, int v) const {
        AdjNode* curr = stations[u].head;
        while (curr != nullptr) {
            if (curr->stationIndex == v) return true;
            curr = curr->next;
        }
        return false;
    }

    bool addConnection(const string& nameA, const string& nameB) {
        int u = findStationIndex(nameA);
        int v = findStationIndex(nameB);
        if (u == -1 || v == -1) {
            cout << "خطأ: إحدى المحطتين أو كلتاهما غير موجودة.\n";
            return false;
        }
        if (u == v || edgeExists(u, v)) return false;

        // إضافة غير موجهة (ثنائية الاتجاه) في بداية القائمة المرتبطة O(1)
        stations[u].head = new AdjNode(v, stations[u].head);
        stations[v].head = new AdjNode(u, stations[v].head);
        return true;
    }

    void displayNetwork() const {
        cout << "\n--- شبكة المترو (" << stationCount << " محطة) ---\n";
        for (int i = 0; i < stationCount; ++i) {
            cout << i + 1 << ". " << stations[i].name << "  <-->  ";
            AdjNode* curr = stations[i].head;
            if (!curr) {
                cout << "(لا توجد وصلات)";
            } else {
                while (curr != nullptr) {
                    cout << stations[curr->stationIndex].name;
                    if (curr->next != nullptr) cout << " | ";
                    curr = curr->next;
                }
            }
            cout << "\n";
        }
    }

    static int calculateZone(int count) {
        if (count <= 5) return 1;
        if (count <= 9) return 2;
        return 3;
    }

    // خوارزمية BFS لإيجاد أقصر طريق بين محطتين
    bool findShortestPath(const string& startName, const string& endName, int& outStationsCount, int& outZone) {
        int start = findStationIndex(startName);
        int end = findStationIndex(endName);

        if (start == -1 || end == -1) {
            cout << "خطأ: تأكد من كتابة اسم محطة البداية والنهاية بشكل صحيح.\n";
            return false;
        }
        if (start == end) {
            cout << "محطة البداية هي نفسها محطة النهاية!\n";
            return false;
        }

        bool visited[MAX_STATIONS] = { false };
        int parent[MAX_STATIONS];
        int distance[MAX_STATIONS];

        for (int i = 0; i < stationCount; ++i) {
            parent[i] = -1;
            distance[i] = -1;
        }

        ManualQueue q;
        visited[start] = true;
        distance[start] = 0;
        q.enqueue(start);

        bool found = false;
        while (!q.isEmpty()) {
            int curr = q.dequeue();
            if (curr == end) {
                found = true;
                break;
            }

            AdjNode* adj = stations[curr].head;
            while (adj != nullptr) {
                int nextIdx = adj->stationIndex;
                if (!visited[nextIdx]) {
                    visited[nextIdx] = true;
                    parent[nextIdx] = curr;
                    distance[nextIdx] = distance[curr] + 1;
                    q.enqueue(nextIdx);
                }
                adj = adj->next;
            }
        }

        if (!found) {
            cout << "لا يوجد مسار متصل بين المحطتين.\n";
            return false;
        }

        outStationsCount = distance[end] + 1; // يشمل محطة البداية والنهاية
        outZone = calculateZone(outStationsCount);

        // زيادة عداد الاستخدام للمحطتين
        stations[start].usageCount++;
        stations[end].usageCount++;

        cout << "\n--- أقصر مسار ---\n";
        printPathRecursive(end, parent); // استخدام Recursion
        cout << "\nعدد المحطات: " << outStationsCount
             << " | المنطقة: Zone " << outZone << "\n";
        return true;
    }

    // فرز المحطات حسب الأكثر استخداماً (Selection Sort) مع عدّاد المقارنات
    void printMostUsedReport() const {
        if (stationCount == 0) {
            cout << "لا توجد محطات في الشبكة.\n";
            return;
        }

        int indices[MAX_STATIONS];
        for (int i = 0; i < stationCount; ++i) indices[i] = i;

        int comparisons = 0;
        for (int i = 0; i < stationCount - 1; ++i) {
            int maxIdx = i;
            for (int j = i + 1; j < stationCount; ++j) {
                comparisons++;
                if (stations[indices[j]].usageCount > stations[indices[maxIdx]].usageCount) {
                    maxIdx = j;
                }
            }
            if (maxIdx != i) {
                int temp = indices[i];
                indices[i] = indices[maxIdx];
                indices[maxIdx] = temp;
            }
        }

        cout << "\n--- تقرير المحطات الأكثر استخداماً ---\n";
        for (int i = 0; i < stationCount; ++i) {
            int idx = indices[i];
            cout << i + 1 << ". " << stations[idx].name
                 << " (مرات الاستخدام: " << stations[idx].usageCount << ")\n";
        }
        cout << "إجمالي عدد المقارنات في Selection Sort: " << comparisons << "\n";
    }

    // تهيئة شبكة افتراضية مكونة من 15 محطة (مستوحاة من مترو القاهرة)
    void seedDefaultNetwork() {
        const char* names[] = {
            "Shubra", "RodElFarag", "Masarra", "Shohadaa", "Attaba",
            "Sadat", "SaadZaghloul", "Dokki", "Bohooth", "CairoUniv",
            "Faisal", "Giza", "Ramses", "Nasser", "Opera"
        };
        for (int i = 0; i < 15; ++i) {
            addStation(names[i]);
        }

        // خط 1
        addConnection("Shubra", "RodElFarag");
        addConnection("RodElFarag", "Masarra");
        addConnection("Masarra", "Shohadaa");
        addConnection("Shohadaa", "Attaba");
        addConnection("Attaba", "Nasser");
        addConnection("Nasser", "Sadat");
        addConnection("Sadat", "SaadZaghloul");

        // خط 2 (تفرع)
        addConnection("Shohadaa", "Ramses");
        addConnection("Ramses", "Attaba");
        addConnection("Sadat", "Opera");
        addConnection("Opera", "Dokki");
        addConnection("Dokki", "Bohooth");
        addConnection("Bohooth", "CairoUniv");
        addConnection("CairoUniv", "Faisal");
        addConnection("Faisal", "Giza");
    }
};

// ==========================================
// 6. البرنامج الرئيسي (Console Menu)
// ==========================================
int main() {
    MetroNetwork metro;
    metro.seedDefaultNetwork();
    Wallet wallet(50.0);

    int choice;
    do {
        cout << "\n====================================\n";
        cout << "   Metro Route Finder (C++ OOP)\n";
        cout << "   الرصيد الحالي: " << fixed << setprecision(2) << wallet.getBalance() << " ج.م\n";
        cout << "====================================\n";
        cout << "1. عرض شبكة المترو والوصلات\n";
        cout << "2. البحث عن أقصر طريق وشراء تذكرة\n";
        cout << "3. شحن المحفظة المالية\n";
        cout << "4. عرض سجل الرحلات\n";
        cout << "5. تقرير المحطات الأكثر استخداماً (Sort)\n";
        cout << "6. وضع المسؤول (إضافة محطة / وصلة)\n";
        cout << "0. خروج\n";
        cout << "اختيارك: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "إدخال غير صحيح.\n";
            continue;
        }

        if (choice == 1) {
            metro.displayNetwork();
        } else if (choice == 2) {
            string startSt, endSt;
            cout << "أدخل اسم محطة البداية (بدون مسافات مثل Sadat): ";
            cin >> startSt;
            cout << "أدخل اسم محطة النهاية (بدون مسافات مثل Giza): ";
            cin >> endSt;

            int stCount = 0, zone = 1;
            if (metro.findShortestPath(startSt, endSt, stCount, zone)) {
                int tType;
                cout << "اختر نوع التذكرة (1: عادية | 2: طالب بنصف السعر): ";
                cin >> tType;

                Ticket* ticket = nullptr;
                if (tType == 2) {
                    ticket = new StudentTicket(startSt, endSt, stCount, zone);
                } else {
                    ticket = new RegularTicket(startSt, endSt, stCount, zone);
                }

                wallet.purchaseTicket(*ticket);
                delete ticket; // استخدام المدمر الافتراضي لمنع تسريب الذاكرة
            }
        } else if (choice == 3) {
            double amount;
            cout << "أدخل المبلغ المراد إضافته: ";
            cin >> amount;
            wallet.addFunds(amount);
        } else if (choice == 4) {
            wallet.printHistory();
        } else if (choice == 5) {
            metro.printMostUsedReport();
        } else if (choice == 6) {
            int adminChoice;
            cout << "\n--- وضع المسؤول (Admin) ---\n";
            cout << "1. إضافة محطة جديدة\n";
            cout << "2. إضافة وصلة بين محطتين\n";
            cout << "اختيارك: ";
            cin >> adminChoice;

            if (adminChoice == 1) {
                string name;
                cout << "أدخل اسم المحطة الجديدة: ";
                cin >> name;
                if (metro.addStation(name)) {
                    cout << "تمت إضافة المحطة بنجاح.\n";
                }
            } else if (adminChoice == 2) {
                string a, b;
                cout << "المحطة الأولى: ";
                cin >> a;
                cout << "المحطة الثانية: ";
                cin >> b;
                if (metro.addConnection(a, b)) {
                    cout << "تمت إضافة الوصلة بنجاح.\n";
                }
            }
        } else if (choice != 0) {
            cout << "خيار غير متاح.\n";
        }

    } while (choice != 0);

    cout << "شكراً لاستخدامك Metro Route Finder!\n";
    return 0;
}
