#include <iostream>
using namespace std;

class Parcel {
public:
    int parcelID;
    string senderName;
    string receiverName;
    string status;
};

// SLL node: one pointer
struct SLLNode {
    Parcel data;
    SLLNode* next;
};

// DLL node: two pointers
struct DLLNode {
    Parcel data;
    DLLNode* next;
    DLLNode* prev;
};

int main() {
    cout << "Parcel size: "
         << sizeof(Parcel) << " bytes" << endl;

    cout << "SLL Node size: "
         << sizeof(SLLNode) << " bytes" << endl;

    cout << "DLL Node size: "
         << sizeof(DLLNode) << " bytes" << endl;

    return 0;
}