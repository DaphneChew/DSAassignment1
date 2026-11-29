#include <iostream>
#include <string>

using namespace std;
const int MAX_PARCELS = 100;

class Parcel{
    private:
        int parcelID;
        string senderName;
        string receiverName;
        string status;
    public:
        Parcel() : parcelID(0), senderName(""), receiverName(""), status("") {}
        Parcel(const int id, const string& s, const string& r, const string& st) : parcelID(id), senderName(s), receiverName(r), status(st) {}
        int getParcelID() const { return parcelID; }
        string getSenderName() const { return senderName; }
        string getReceiverName() const { return receiverName; }
        string getStatus() const { return status; }
        void setParcelStatus(const string& st) { status = st; }
};

class ParcelManagement{
    private:
        Parcel pacels[MAX_PARCELS];
        int parcelsCount;
    public:
        ParcelManagement() : parcelsCount(0) {}
        void addParcel( int parcelID, const string& senderName, const string& receiverName, const string& status) {
            if (parcelsCount < MAX_PARCELS) {
                Parcel p(parcelID, senderName, receiverName, status);
                pacels[parcelsCount++] = p;
            }
        }
        void updateParcelStatus(int parcelID, const string& status) {
            for (int i = 0; i < parcelsCount; ++i) {
                if (pacels[i].getParcelID() == parcelID) {
                    pacels[i].setParcelStatus(status);
                    break;
                }
            }
        }
        string getParcelStatus(int parcelID) const {
            for (int i = 0; i < parcelsCount; ++i) {
                if (pacels[i].getParcelID() == parcelID) {
                    return pacels[i].getStatus();
                }
            }
            return "Parcel not found";
        }
        string getParcelDetails(int parcelID) const {
            for (int i = 0; i < parcelsCount; ++i) {
                if (pacels[i].getParcelID() == parcelID) {
                    return "Sender: " + pacels[i].getSenderName() + ", Receiver: " + pacels[i].getReceiverName() + ", Status: " + pacels[i].getStatus();
                }
            }
            return "Parcel not found";
        }
        void viewAllParcels() const {
            for (int i = 0; i < parcelsCount; ++i) {
                cout << "Parcel ID: " << pacels[i].getParcelID() << ", Sender: " << pacels[i].getSenderName() << ", Receiver: " << pacels[i].getReceiverName() << ", Status: " << pacels[i].getStatus() << endl;
            }
        }
};

class User{
private:
    string username;
    string password;
    string role;
public:
    User( string u, string p, string r) : username(u), password(p), role(r) {}
    bool login(string u, string p) {
        return (username == u && password == p);
    }
    string getUsername() const { return username; }
    string getPassword() const { return password; }
    string getRole() const { return role; }
    void displayUserInfo() {
        cout << "Username: " << username << ", Role: " << role << endl;
    }
};

class Admin:public User{
    private:
        string adminID;

    public:
        Admin(string u, string p) : User(u, p, "Admin"), adminID(u) {}
        string getAdminID() const { return adminID; }
        void addParcel( ParcelManagement& pm, int parcelID,  string senderName, string receiverName, const string& status){
            pm.addParcel(parcelID, senderName, receiverName, status);
        }
        void viewAllParcels(ParcelManagement& pm){
            pm.viewAllParcels();
        }
    };
      

class DeliveryStaff:public User{
    private:
        string staffID;
    public:
        DeliveryStaff(string u, string p) : User(u, p, "DeliveryStaff"), staffID(u) {}
        string getStaffID() const { return staffID; }
        void updateParcelStatus(ParcelManagement& pm, int parcelID, const string& status){
            pm.updateParcelStatus(parcelID, status);
        }
};

class Customer:public User{
    private:
        string customerID;

    public:
        Customer(string u, string p) : User(u, p, "Customer"), customerID(u) {}
        string getCustomerID() const { return customerID; }
        void checkParcelStatus(ParcelManagement& pm, int parcelID){
            cout << "Parcel Details: " << pm.getParcelDetails(parcelID) << endl;
        }
};

