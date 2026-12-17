#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <chrono>

using namespace std;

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

struct ParcelNode {
    Parcel data;
    ParcelNode* next;
    ParcelNode* prev;

    ParcelNode(const Parcel& p) : data(p), next(nullptr), prev(nullptr) {}
};

class ParcelManagement{
    private:
        ParcelNode* head = NULL;
        ParcelNode* tail = NULL;
        int parcelsCount;
    public:
        ParcelManagement() : head(NULL), tail(NULL), parcelsCount(0) {}

        ~ParcelManagement() {
            ParcelNode* current = head;
            while (current != NULL) {
                ParcelNode* nextNode = current->next;
                delete current;
                current = nextNode;
            }
            head = NULL;
            tail = NULL;
            parcelsCount = 0;
        }

        // New function for assignment 2
        bool deleteParcel(int parcelID){
            ParcelNode* currNode = head;
            while ((currNode != NULL) && (currNode->data.getParcelID() != parcelID)){
                currNode = currNode-> next;
            }

            if(currNode == NULL ){ 
                return false;
            }else if( head == tail && currNode == head){ // Only one node in the list
                head = NULL;
                tail = NULL;
            }else if( currNode == head){ // Delete first node
                head = currNode->next;
                head->prev = NULL;
            }else if( currNode == tail) { // Delete last node
                tail = tail-> prev;
                tail->next = NULL;
            }else{                        // delete middle node
                currNode->prev->next = currNode->next;
                currNode->next->prev = currNode->prev;
            }
            delete currNode; 
            parcelsCount--;
            return true;
        }

        void displayForward(){
            ParcelNode* currNode = head;
            int num =1;

            if(currNode == NULL){ 
                cout << " No parcel record." << endl;
                return;
            }

            bubbleSortParcels();

            while(currNode){
                cout << num << ". " << currNode->data.getParcelDetails() << endl;
                currNode = currNode->next;
                num++;
            }
            cout << "Total parcel in list: " << parcelsCount << endl;
        }

        void displayBackward(){
            ParcelNode* currNode = tail;
            int num =1;

            if(currNode == NULL){ 
                cout << " No parcel record." << endl;
                return;
            }

            bubbleSortParcels();

            while(currNode){
                cout << num << ". " << currNode->data.getParcelDetails() << endl;
                currNode = currNode->prev;
                num++;
            }
            cout << "Total parcel in list: " << parcelsCount << endl;
        }

        //Add node to the end of the list
        bool addParcel( int parcelID, const string& senderName, const string& receiverName, const string& status) {
            if (searchParcel(parcelID) != NULL) {
                cout << "Parcel ID " << parcelID << " already exists. Duplicate record not added." << endl;
                return false;
            }
            Parcel p(parcelID, senderName, receiverName, status);
            ParcelNode* newNode = new ParcelNode(p);

            if (head == NULL) { // If the list is empty
                head = newNode;
                tail = newNode;
            } else { // If the list is not empty
                tail->next = newNode;
                newNode->prev = tail;
                tail = newNode;
            }
            parcelsCount++;
            return true;
        }
        bool updateParcelStatus(int parcelID, const string& status) {
            if(head == NULL){
                return false;
            }
            ParcelNode* found = searchParcel(parcelID);
            if(found == NULL){
                return false;
            }
            found ->data.setParcelStatus(status);
            return true;

            /*quickSortParcels(parcels, 0, parcelsCount - 1, sortComp, sortSwap);
            Parcel found = binarySearchParcel(parcelID, parcels, searchComp);
            if (found.getParcelID() != 0) {
                for (int i = 0; i < parcelsCount; ++i) {
                    if (parcels[i].getParcelID() == parcelID) {
                        parcels[i].setParcelStatus(status);
                        return true;
                    }
                }
            }
            return false;*/
        }

        string getStatus(int parcelID) {
            if(head == NULL){
                return "No parcel records." ;
            }

            ParcelNode* found = searchParcel(parcelID);
            if( found != NULL){
                return found->data.getParcelStatus();
            }else{
                return "Parcel not found.";
            }
        }

        string getParcelDetails(int parcelID) {
            if(head == NULL){
                return "No parcel records." ;
            }
            ParcelNode* found = searchParcel(parcelID);
            if( found == NULL){
                return "Parcel not found.";
            }else{
                return found->data.getParcelDetails();
            }
        }
         
/*        void viewAllParcels(int sortOrder) {
            int comp = 0, swap = 0 ;
            bubbleSortParcels();

            cout << endl;
            cout << "\n=== Algorithm Analysis ===" << endl;
            cout << "Bubble Sort Comparisons: " << comp << endl;
            cout << "Bubble Sort Swaps: " << swap << endl;

            for (int i = 0; i < parcelsCount; ++i) {
                cout << (i+1) << ". " << parcels[i].getParcelDetails() << endl;
            }
        }
*/
/*        void getParcelDetailsByIndex(int targetID) {

            int index, searchComp =0;
            index  = sequentialSearchParcels(targetID, searchComp);

            cout << "\n=== Algorithm Analysis ===" << endl;
            cout << "Sequential Search Comparisons: " << searchComp << endl;

            cout << endl;

            if (index >= 0 && index < parcelsCount) {
                cout << "Parcel details: "<< endl;
                cout<< parcels[index].getParcelDetails() << endl;
            }else {
                cout << "Parcel not found" << endl;
            }
        }
*/
        // Sorting Method
        // Updated buubleSort for linked list
        void bubbleSortParcels(){

            if (head == NULL || head->next == NULL) { // Empty or only 1 node
                return; 
            }
            
            Parcel temp;
            bool sorted = false;
            ParcelNode* currNode;
            ParcelNode* lastPtr = NULL;
            
            while(!sorted){
                sorted = true;
                ParcelNode* currNode = head;
                while(currNode->next != lastPtr){
                    if (currNode->data.getParcelID() > currNode->next->data.getParcelID()) {
                        temp = currNode->data;
                        currNode->data = currNode->next->data;
                        currNode->next->data = temp;
                        sorted = false;
                    }
                    currNode = currNode->next;
                }
                lastPtr = currNode;
            }
        }
        /*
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

            auto start = chrono::high_resolution_clock::now();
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

            auto end = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
            cout << "Sorted Sequential Search Execution Time: " << duration.count() << " microseconds" << endl;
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
        */
        void loadFromFile(string filename)
        {
            int loadedCount = 0;
            ifstream inFile(filename);

            if(!inFile){
                cout << "Fail to open " << filename <<". Starting with an empty list." << endl;
                return;
            }

            string line;
            getline(inFile,line); // skip the header line

            while(getline(inFile,line)){
                if(line.empty()){
                    continue;
                }

                stringstream ss(line);
                string id,  sender, receiver,status;

                getline(ss, id, ',');
                getline(ss, sender, ',');
                getline(ss, receiver, ',');
                getline(ss, status, ',');   

                if(!id.empty()){
                    int parcelID = stoi(id);
        
                    if(searchParcel(parcelID) == NULL){
                        Parcel p(parcelID, sender, receiver, status);
                        ParcelNode* newNode = new ParcelNode(p);
                        if (head == NULL()){ // Is the list have no node
                            head = newNode;
                            tail = newNode;
                        }else{
                            tail->next = newNode;
                            newNode->prev = tail;
                            tail = newNode;
                        }
                        parcelsCount++;
                        loadedCount++;
                    }
                }
            }
            inFile.close();

            cout << loadedCount << " parcel records loaded successfully." << endl;
        }  
        
        //Search node in linked list
        ParcelNode* searchParcel(int parcelID){
            ParcelNode* currNode = head;
            while(currNode != NULL){
                if(currNode->data.getParcelID() == parcelID){
                    return currNode;
                }
                currNode = currNode->next;
            }
            return NULL; // Not found
        }

        void saveToFile(string filename){
            ofstream outFile(filename);

            if(!outFile){
                cout << "Error: could not save records to " << filename << ". Please try again." << endl;
                return;
            }

            outFile <<" # parcelID,senderName,receiverName,status" << endl;

            ParcelNode* currNode = head;
            while ( currNode != NULL){
                outFile << currNode->data.getParcelID() << ", " 
                        << currNode->data.getSenderName() << ", "
                        << currNode->data.getReceiverName() << ", "
                        << currNode->data.getParcelStatus()
                        << endl;
                currNode = currNode->next;
            }
            outFile.close();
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
               cout << " 2. Delete parcel " << endl;
               cout << " 3. View all parcel " << endl;
               cout << " 4. Log out " << endl;
               cout << "Enter your choice (1-4): " ;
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


                   if (addParcel(pm, parcelID, sender, receiver, status)) {
                       cout << " Parcel " << parcelID << " added successfully!" << endl;
                   } else {
                       cout << "Failed to add parcel " << parcelID << "." << endl;
                   }

                   break;
               }


               case 2:{
                   deleteParcelsMenu(pm);
                   break;
               }


               case 3:{
                   viewAllParcels(pm);
                   break;
               }


               case 4:{
                   cout << "Logging out..." << endl;
                   break;
               }
              
               default:{
                   cout << "Invalid choice. Please try again." << endl;
                   cout << endl;
                   break;
               }


               }
           }while(choice !=4);


       }


       bool addParcel( ParcelManagement& pm, int parcelID,  string senderName, string receiverName, const string& status){
           return pm.addParcel(parcelID, senderName, receiverName, status);
       }


        void deleteParcelsMenu(ParcelManagement& pm){
           int parcelID;


           cout << "---Delete Parcel---" << endl;
           cout << endl;
           cout <<" *** Back to previous menu, press 1. *** " << endl;
           cout << " Enter Parcel ID to delete";
           cin >> parcelID;

           if( parcelID == 1 ){ return; }

           cin.ignore();
           if( pm.deleteParcel(parcelID)) {
               pm.saveToFile("parcelsRecord.txt");
               cout << " Parcel " << parcelID << " delete and file update successfully!" << endl;
           }else{
               cout << " Parcel " << parcelID << " not found, please try again" << endl;
           }


        }


        void viewAllParcels(ParcelManagement& pm){

            int sortOrder;
 
            cout << "Select display order: " << endl;
            cout << " 1. Ascending  (A-Z / Smallest to Largest) " << endl;
            cout << " 2. Descending (Z-A / Largest to Smallest) " << endl;
            cout << " 3. Back to previous menu" << endl;
            cout << "Enter your option (1-3): ";
            cin >> sortOrder;
            cout << endl;

            while(sortOrder < 1 || sortOrder > 3){
                cout << "Invalid option, select between 1 and 3." << endl;
                cout << "Enter your option (1-3): ";
                cin >> sortOrder;
            }

            if(sortOrder==3){ return; }

            cout << "---Parcel List: ---"<< endl;
            if(sortOrder==1){
                pm.displayForward();
            }else{
                pm.displayBackward();
            }

            cout << endl;

            char searchChoice;
            cout << "\nDo you want to search for a specific Parcel ID? (y/n): ";
            cin >> searchChoice;

            if (searchChoice == 'y' || searchChoice == 'Y') {
                int targetID;
                cout << "Enter Parcel ID to search: ";
                cin >> targetID;
                ParcelNode* found = pm.searchParcel(targetID);
                if (found != NULL) {
                    cout << "Parcel Details: " << found->data.getParcelDetails() << endl;
                } else {
                    cout << "Parcel not found." << endl;
                }
                
            }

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

        void updateParcelStatus(ParcelManagement &pm){
            int parcelID,statusChoice;
            string status;
            cout << "Enter Parcel ID: ";
            cin >> parcelID;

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
                        status = "Out for Delivery";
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
            }
            while (statusChoice < 1 || statusChoice > 6);
            if (statusChoice >= 1 && statusChoice <= 5) {
                //int sortComp = 0, sortSwap = 0, searchComp = 0;
                if (!pm.updateParcelStatus(parcelID, status)) {
                    cout << "Parcel ID not found. Status update failed." << endl;
                } else {
                    /*cout << "\n=== Algorithm Analysis ===" << endl;
                    cout << "Quick Sort Comparisons: " << sortComp << endl;
                    cout << "Quick Sort Swaps: " << sortSwap << endl;
                    cout << "Binary Search Comparisons: " << searchComp << endl;
                    */
                    pm.saveToFile("parcelsRecord.txt");
                    cout << "Parcel status changed successfully!" << endl;
                    cout << "New Status: " << status << endl;
                }
            }
        }

        void deliveryStaffMenu(ParcelManagement& pm) {
            int choice;

            do {
                cout << "Delivery Staff menu" << endl;
                cout << "1. Update parcel status" << endl;
                cout << "2. Log out" << endl;
                cout << "Enter your choice: ";
                cin >> choice;

                switch (choice) {
                    case 1: {
                        updateParcelStatus(pm);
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
                    checkParcelStatus(pm);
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

        void checkParcelStatus(ParcelManagement& pm){
            int parcelID;
            cout << "Enter Parcel ID: ";
                    cin >> parcelID;
            cout << "Parcel Status: " << pm.getStatus(parcelID) << endl; 
            cout << endl;
        }

        void viewParcelDetails(ParcelManagement& pm, int parcelID){
            string details = pm.getParcelDetails(parcelID);
            cout << "Parcel Details: " << details << endl;
        }
};

int main(){

    ParcelManagement pm;
    Admin admin("admin01","12345");
    DeliveryStaff deliveryStaff("deliverystaff01","12345");
    Customer customer("customer01","12345");
    pm.loadFromFile("parcelsRecord.txt");

    int choice;
    do{
        cout << "Parcel Delivery Tracking System" << endl;
        cout << "Please select your role:" << endl;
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
            deliveryStaff.deliveryStaffMenu(pm);
            break;

        case 3:
            admin.adminMenu(pm);
            break;

        case 4:
            pm.saveToFile("parcelsRecord.txt");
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