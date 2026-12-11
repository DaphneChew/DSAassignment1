#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <chrono>

using namespace std;
const int MAX_PARCELS = 1500;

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
        string getParcelStatus() const { return status; }
        void setParcelStatus(const string& st) { status = st; }
        string getParcelDetails() const {
            return "Parcel ID: " + to_string(parcelID) + ", Sender: " + senderName + ", Receiver: " + receiverName + ", Status: " + status;
        }
};

class ParcelManagement{
    private:
        Parcel parcels[MAX_PARCELS];
        int parcelsCount;
    public:
        ParcelManagement() : parcelsCount(0) {}
        void addParcel( int parcelID, const string& senderName, const string& receiverName, const string& status) {
            if (parcelsCount < MAX_PARCELS) {
                Parcel p(parcelID, senderName, receiverName, status);
                parcels[parcelsCount++] = p;
            }
        }
        bool updateParcelStatus(int parcelID, const string& status, int &sortComp, int &sortSwap, int &searchComp) {
            sortComp = 0, sortSwap = 0, searchComp = 0;
            if (parcelsCount == 0) {
                return false; // No parcels to update
            }
            quickSortParcels(parcels, 0, parcelsCount - 1, sortComp, sortSwap);
            Parcel found = binarySearchParcel(parcelID, parcels, searchComp);
            if (found.getParcelID() != 0) {
                for (int i = 0; i < parcelsCount; ++i) {
                    if (parcels[i].getParcelID() == parcelID) {
                        parcels[i].setParcelStatus(status);
                        return true;
                    }
                }
            }
            return false;
        }

        // new function
        string checkParcelStatus(int parcelID, int &comp, int &swap, int &searchComp) { 
            comp = 0;
            swap = 0;
            searchComp = 0;
            int index;
            quickSortParcels(parcels, 0, parcelsCount - 1, comp, swap);
            index = sequentialSearchParcels(parcelID, searchComp);
            if (index == -1) {
                return "Parcel not found!";
            }

            return parcels[index].getParcelStatus();
        }

        string getParcelStatus(int parcelID) const {
            for (int i = 0; i < parcelsCount; ++i) {
                if (parcels[i].getParcelID() == parcelID) {
                    return parcels[i].getParcelStatus();
                }
            }
            return "Parcel not found";
        }
        string getParcelDetails(int parcelID) {
            int comp = 0, swap = 0;
            bubbleSortParcels(comp, swap, 1); 

            Parcel found= binarySearchParcel(parcelID, parcels, comp);
            if (found.getParcelID() != 0) {
                return found.getParcelDetails();
            }
            else {
                return "Parcel not found";
            }
        }
         
        void viewAllParcels() const {
            for (int i = 0; i < parcelsCount; ++i) {
                cout << (i+1) << ". " << parcels[i].getParcelDetails() << endl;
            }
        }

        // Sorting Method
        void bubbleSortParcels(int &comp, int &swap, int order) {
            comp = 0;
            swap = 0;
            Parcel temp;
            bool sorted = false;
            
            auto start = chrono::high_resolution_clock::now();
            if(order == 1){
                for( int pass =1; (pass<parcelsCount)&&!sorted; ++pass){
                    sorted = true;
                    for (int x=0; x <(parcelsCount-pass); ++x){
                        comp++; // Count each ID comparison
                        if (parcels[x].getParcelID() > parcels[x + 1].getParcelID()){
                            temp = parcels[x];
                            parcels[x]= parcels[x+1];
                            parcels[x+1] = temp;
                            swap++; // Count each completed swap
                            sorted = false;
                        }
                    }
                }
            }
            else if(order == 2){
            for( int pass =1; (pass<parcelsCount)&&!sorted; ++pass){
                    sorted = true;
                    for (int x=0; x < parcelsCount-pass; ++x){
                        comp++; // Count each ID comparison
                        if (parcels[x].getParcelID() < parcels[x + 1].getParcelID()){
                            temp = parcels[x];
                            parcels[x]= parcels[x+1];
                            parcels[x+1] = temp;
                            swap++; // Count each completed swap
                            sorted = false;
                        }
                    }
                }
            }
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            cout << "Bubble Sort Execution Time: " << duration.count() << " microseconds" << endl;

        }

        void quickSortParcels(Parcel arr[], int first, int last, int &comp, int &swap) {
            int cut;
            bool firstCall = (first == 0 && last == parcelsCount - 1);
            auto start = chrono::high_resolution_clock::now();
            if (first < last)
             {
                cut = partition(arr, first, last, comp, swap);
                quickSortParcels(arr, first, cut, comp, swap);
                quickSortParcels(arr, cut + 1, last, comp, swap);
            }
            if (firstCall) {
                auto end = chrono::high_resolution_clock::now();

                auto duration = chrono::duration_cast<chrono::microseconds>(end - start);

                cout << "Quick Sort Execution Time: "
                    << duration.count() << " microseconds" << endl;
            }
        }
        int partition(Parcel arr[], int first, int last, int &comp, int &swap) {
            int pivot = arr[first].getParcelID();
            Parcel temp;
            int loop, cutPoint, bottom, top;
            bottom = first;
            top = last;
            loop = 1;
            while (loop)
                {
                while (arr[top].getParcelID()>pivot)
                {   comp++;
                    top--;
                }
                while(arr[bottom].getParcelID()<pivot)
                    {comp++;
                    bottom++;
                }
                if (bottom<top)
                {
                    temp=arr[bottom];
                    arr[bottom]=arr[top];
                    arr[top]=temp;
                    swap++;
                    bottom++;
                    top--;
                }
                else
                {
                loop=0; //loop false
                cutPoint = top;
                }
            } 
            return cutPoint;
            } 


        // searching method
        int sequentialSearchParcels(int key, int &comp) {
            comp = 0;
            int index = -1;

            auto start = chrono::high_resolution_clock::now();
            for (int p = 0; p < parcelsCount; p++) {
                comp++;

                if (key == parcels[p].getParcelID()) {
                    index = p;
                    break;
                }
            }
            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            cout << "Sequential Search Execution Time: " << duration.count() << " microseconds" << endl;

            return index;
        }

        int sortedSeqSearch( int key, Parcel parcels[], int n, int &comp){
            comp = 0;
            int index = -1;
            for( int p = 0; p < n ; p++){
                comp++;
                if(key < parcels[p].getParcelID()){
                    break;
                }
                comp++;
                if(key == parcels[p].getParcelID()){
                    index = p;
                    break;
                }
            }
            return index;
        }

        Parcel binarySearchParcel(int id, Parcel arr[], int& comp)
        {
            comp = 0;
            bool found = false;
            int index = -1;
            int MiIDDLE, LEFT=0, RIGHT=parcelsCount-1;

            auto start = chrono::high_resolution_clock::now();
            while (LEFT <= RIGHT && !found)
            {
                MiIDDLE = (LEFT + RIGHT) / 2;
                comp++;
                if (arr[MiIDDLE].getParcelID() == id)
                {
                    found = true;
                    index = MiIDDLE;
                }
                else if (arr[MiIDDLE].getParcelID() > id)
                    RIGHT = MiIDDLE - 1;
                else
                    LEFT = MiIDDLE + 1;
            }

            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            cout << "Binary Search Execution Time: "<< duration.count() << " microseconds" << endl;

            if (found)
                return arr[index];
            else
                return Parcel(); // Return an empty Parcel object if not found
        }

        void loadFromFile(string filename, int n)
        {
            int loadedCount = 0;
            ifstream inFile(filename);

            if(!inFile){
                cout << "Fail to open " << filename << endl;
                return;
            }

            string line;
            getline(inFile,line); // skip the header line

            for (int i = 0; i < n && parcelsCount < MAX_PARCELS; i++) {
                if (!getline(inFile, line))
                    break;

                stringstream ss(line);
                string id,  sender, receiver,status;

                getline(ss, id, ',');
                getline(ss, sender, ',');
                getline(ss, receiver, ',');
                getline(ss, status, ',');   
                
                Parcel p(stoi(id), sender, receiver, status);

                parcels[parcelsCount] = p;
                parcelsCount++;
                loadedCount++;

            }
            inFile.close();

            cout << loadedCount << " parcel records loaded successfully." << endl;

        }  
};

class User{
protected:
    string username;
    string password;
public:
    User( string u, string p) : username(u), password(p) {}
    virtual ~User() {}

    bool login(string u, string p) {
        return (username == u && password == p);
    }
    string getUsername() const { return username; }
    string getPassword() const { return password; }
    virtual string getRole() const=0;
    void displayUserInfo() {
        cout << "Username: " << username << ", Role: " << getRole() << endl;
    }
};

class Admin:public User{
    private:
        string adminID;

    public:
        Admin(string u, string p) : User(u, p), adminID(u) {}
        string getAdminID() const { return adminID; }
        string getRole() const override { return "Admin"; }

        void adminMenu(ParcelManagement& pm){
            int choice;
            do{
                cout << "Admin menu" << endl;
                cout << " 1. Add new parcel " << endl;
                cout << " 2. View all parcel " << endl;
                cout << " 3. Log out " << endl;
                cout << "Enter your choice (1-3): " ;
                cin >> choice;

                switch (choice)
                {
                case 1:{
                    int parcelID;
                    string sender, receiver, status;

                    cout << " Enter Parcel ID: ";
                    cin >> parcelID;

                    cin.ignore();

                    cout << " Enter Sender name: ";
                    getline(cin, sender);

                    cout << " Enter Receiver name: ";
                    getline(cin, receiver);

                    cout << " Enter status: ";
                    getline(cin, status);

                    addParcel(pm, parcelID, sender, receiver, status);

                    cout << " Parcel " << parcelID << " added successfully!" << endl;

                    break;
                }

                case 2:{
                    viewAllParcels(pm);
                    break;
                }

                case 3:{
                    cout << "Logging out..." << endl;
                    break;
                }
                
                default:{
                    cout << "Invalid choice. Please try again." << endl;
                    cout << endl;
                    break;
                }

                }
            }while(choice !=3);

        }

        void addParcel( ParcelManagement& pm, int parcelID,  string senderName, string receiverName, const string& status){
            pm.addParcel(parcelID, senderName, receiverName, status);
        }

        void viewAllParcels(ParcelManagement& pm){

            int sortOption, sortOrder;
            int comp = 0, swap = 0 ;

/* 
            cout << "View All Parcel" << endl;
            cout << " Sort parcel by: " << endl;
            cout << " 1. Parcel ID " << endl;
            cout << " 2. Sender Name " << endl;
            cout << " 3. Receiver Name " << endl;
            cout << " 4. Status " << endl;
            cout << " 0. Back to previous menu" << endl;
            cout << "Please select your option (0-4): ";
            cin >> sortOption;
            cout << endl;

            while(sortOption < 0 || sortOption > 4){
                cout << "Invalid option, please select between 0 and 4." << endl;
                cout << "Please select your option (0-4): ";
                cin >> sortOption;
            }

            if(sortOption==0){ return; }
 */           
            cout << "Select sorting order: " << endl;
            cout << " 1. Ascending  (A-Z / Smallest to Largest) " << endl;
            cout << " 2. Descending (Z-A / Largest to Smallest) " << endl;
            cout << " 3. Back to previous menu" << endl;
            cout << "Enter your option (0-2): ";
            cin >> sortOrder;
            cout << endl;

            while(sortOrder < 0 || sortOrder > 3){
                cout << "Invalid option, select between 0 and 2." << endl;
                cout << "Enter your option (0-3): ";
                cin >> sortOrder;
            }

            if(sortOrder==3){ return; }

            pm.bubbleSortParcels(comp, swap, sortOrder);

            cout << "---Parcel List: ---";
            pm.viewAllParcels();

            cout << endl;

        }
    };
      

class DeliveryStaff:public User{
    private:
        string staffID;
    public:
        DeliveryStaff(string u, string p) : User(u, p), staffID(u) {}
        string getStaffID() const { return staffID; }
        string getRole() const override { return "Delivery Staff"; }

        void deliveryStaffnMenu(ParcelManagement& pm) {
            int parcelID, choice, statusChoice;
            int comp = 0;
            string status;

            do {
                cout << "Delivery Staff menu" << endl;
                cout << "=== Update Parcel Status ===" << endl;
                cout << "1. Change parcel status" << endl;
                cout << "2. Log out" << endl;
                cout << "Enter your choice: ";
                cin >> choice;

                switch (choice) {
                    case 1: {
                        cout << "Enter Parcel ID: ";
                        cin >> parcelID;

                        // Step 1: Search for the parcel
                        int index = pm.sequentialSearchParcels(parcelID, comp);

                        if (index == -1) {
                            cout << "Parcel not found!" << endl;
                            break;
                        }

                        // Step 2: Display current status
                        cout << "Current parcel status: "
                            << pm.getParcelStatus(parcelID) << endl;

                        // Step 3: Select new status
                        cout << "\nChoose new status:" << endl;
                        cout << "1. Pending" << endl;
                        cout << "2. Picked Up" << endl;
                        cout << "3. In Transit" << endl;
                        cout << "4. Out for Delivery" << endl;
                        cout << "5. Delivered" << endl;
                        cout << "6. Cancel" << endl;

                        do {
                            cout << "Enter your choice: ";
                            cin >> statusChoice;

                            switch (statusChoice) {
                                case 1:
                                    status = "Pending";
                                    break;
                                case 2:
                                    status = "Picked Up";
                                    break;
                                case 3:
                                    status = "In Transit";
                                    break;
                                case 4:
                                    status = "Out For Delivery";
                                    break;
                                case 5:
                                    status = "Delivered";
                                    break;
                                case 6:
                                    cout << "Status update cancelled." << endl;
                                    break;
                                default:
                                    cout << "Invalid choice. Please enter 1-6." << endl;
                            }
                        } while (statusChoice < 1 || statusChoice > 6);

                        // Step 4: Update parcel status
                        if (statusChoice >= 1 && statusChoice <= 5) {
                            pm.updateParcelStatus(index, status);

                            cout << "Parcel status changed successfully!" << endl;
                            cout << "New Status: " << status << endl;
                        }

                        break;
                    }

                    case 2:
                        cout << "Logging out..." << endl;
                        break;

                    default:
                        cout << "Invalid choice. Please try again." << endl;
                }

                cout << endl;

            } while (choice != 2);
        }

        void updateParcelStatus(ParcelManagement& pm, int index, const string& status){
            pm.updateParcelStatus(index, status);
        }
};

class Customer:public User{
    private:
        string customerID;

    public:
        Customer(string u, string p) : User(u, p), customerID(u) {}
        string getCustomerID() const { return customerID; }
        string getRole() const override { return "Customer"; }

        void customerMenu(ParcelManagement& pm){
            int choice, parcelID;
            do{
                cout << "Customer menu" << endl;
                cout << " 1. Check parcel status " << endl;
                cout << " 2. View parcel details " << endl;
                cout << " 3. Log out " << endl;
                cout << "Enter your choice (1-3): " ;
                cin >> choice;

                switch (choice)
                {
                case 1:{
                    int parcelID;
                    int comp=0, swap=0,searchComp=0;
                    string status;

                    cout << "Enter Parcel ID: ";
                    cin >> parcelID;

                    status = pm.checkParcelStatus(parcelID, comp, swap, searchComp);

                    cout << "\nParcel Status: " << status << endl;
                    cout << "\n=== Algorithm Analysis ===" << endl;
                    cout << "Quick Sort Comparisons: " << comp << endl;
                    cout << "Quick Sort Swaps: " << swap << endl;
                    cout << "Sequential Search Comparisons: " << searchComp << endl;
                    cout << endl;

                    break;
                }
                case 2:
                    cout << "Enter Parcel ID: ";
                    cin >> parcelID;
                    viewParcelDetails(pm, parcelID);
                    break;

                case 3:
                    cout << "Logging out..." << endl;
                    break;

                default:
                    cout << "Invalid choice. Please try again." << endl;
                    cout << endl;
                    break;
                }
            }while(choice !=3);
        }

        void checkParcelStatus(ParcelManagement& pm, int parcelID){
            cout << "Parcel Status: " << pm.getParcelStatus(parcelID) << endl;
        }
        void viewParcelDetails(ParcelManagement& pm, int parcelID){
            cout << "Parcel Details: " << pm.getParcelDetails(parcelID) << endl;
        }
};

int main(){

    ParcelManagement pm;
    Admin admin("admin01","12345");
    DeliveryStaff deliveryStaff("deliverystaff01","12345");
    Customer customer("customer01","12345");
    pm.loadFromFile("parcelsRecord.txt", MAX_PARCELS);

    int choice;
    do{
        cout << "Parcel Delivery Tracking System" << endl;
        cout << "Please selec your role:" << endl;
        cout << " 1. Customer " << endl;
        cout << " 2. Delivery Staff " << endl;
        cout << " 3. Admin " << endl;
        cout << " 4. Exit program " << endl;
        cout << "Enter your choice (1-4): " ;
        cin >> choice;
        cout << endl;

        switch (choice)
        {
        case 1:
            customer.customerMenu(pm);
            break;
        
        case 2:
            deliveryStaff.deliveryStaffnMenu(pm);
            break;

        case 3:
            admin.adminMenu(pm);
            break;

        case 4:
            cout << " Thank you for using this system " << endl;
            cout << " Exiting program..." << endl;
            break;
        
        default:
            cout << "Invalid choice. Please try again." << endl;
            cout << endl;
            break;

        }
    }while(choice !=4);
}