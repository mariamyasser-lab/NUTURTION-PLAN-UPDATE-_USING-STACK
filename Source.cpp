
#include<iostream>
#include<string>
using namespace std;
struct Nutritionplan {
    int clientid;
    string planid;
    string diettype;
    int daliycalories;
};
struct adjustment {
    int clientid;
    string planid;
    string fliedname;
    string oldvalue;
    string newvalue;
};
Nutritionplan Plans[4]{
{101,"P01", "WIEGHT MANAGMENT",1800},
{102,"P02","MUSCLE SUPPORT",2200},
{103,"P03","BALANCE NUTURTION",2000},
{104,"P04","HEALTHY LIFESTYLE",1900}
};
const int max_size = 100;
adjustment stack[max_size];
int topX = -1;
bool STisempty() {
    return(topX == -1);
}
bool STisFull() {
    return(topX == max_size - 1);
}
int size() {
    return topX + 1;
}
void STpush(adjustment value) {
    if (STisFull()) {
        cout << "stack overflow!Cannt add adjustment" << "\n";
        return;
    }
    topX++;
    stack[topX] = value;
    cout << "Adjustment has been Added Sucessfully" << "\n";
}
bool STpop(adjustment& removed) {
    if (STisempty()) {
        cout << "Stack underflow! Stack is emptyyy" << "\n";
        return false;
    }
    removed = stack[topX];
    topX--;
    return true;
}
bool Topstack(adjustment& value) {
    if (STisempty()) {
        cout << "Stack is Empty,No Adjustment is Avaliable" << "\n";
        return false;
    }
    value = stack[topX];
    return true;
}
void STdisplaytop() {
    adjustment latest;
    if (Topstack(latest)) {
        cout << "****LATEST ADJUSTEMENT****" << "\n";
        cout << "CLIENT ID: " << latest.clientid << "\n";
        cout << "PLAN ID: " << latest.planid << "\n";
        cout << "FLIED CHANED: " << latest.fliedname << "\n";
        cout << "OLD VALUE: " << latest.oldvalue << "\n";
        cout << "NEW VALUE: " << latest.newvalue << "\n";
    }
}
void STUndoLatestAdjustment() {
    if (STisempty()) {
        cout << "NO AVAILABLE ADJUSTMENTS TO UNDO"<<"\n";
        return;
    }
    adjustment removed;
    if (!Topstack(removed))
        return;
    int index = -1;
    for (int i = 0; i < 4; i++) {
        if (Plans[i].clientid == removed.clientid) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        cout << "CLIENT NOT FOUND!! CANNOT UNDO ADJUSTMENT"<<"\n";
        return;
    }
    if (removed.fliedname == "DIET TYPE") {
        Plans[index].diettype = removed.oldvalue;
    }
    else if (removed.fliedname == "DAILY CALORIES") {
        Plans[index].daliycalories = stoi(removed.oldvalue);
    }
    else {
        cout << "UNKNOWN ADJUSTMENT FIELD"<<"\n";
        return;
    }
    if (STpop(removed)) {
        cout << "LATEST ADJUSTMENT HAS BEEN UNDONE"<<"\n";
        cout << "**** RESTORED ADJUSTMENT ****"<<"\n";
        cout << "CLIENT ID:   " << removed.clientid << "\n";
        cout << "FIELD CHANGED:  " << removed.fliedname << "\n";
        cout << "OLD VALUE:  " << removed.oldvalue << "\n";
        cout << "NEW VALUE:  " << removed.newvalue << "\n";
    }
}
void STDisplayconsulationUPDATES() {
    if (STisempty()) {
        cout << "NO AVAILIBLE ADJUSTMENTS " << "\n";
        return;
    }
    cout << "RECENT CONSLUTION UPDATES(ADJUSTMENTS)!!" << "\n";
    for (int i = topX; i >= 0; i--) {
        cout << "CLIENT ID" << stack[i].clientid << "\n";
        cout << "PLAN ID " << stack[i].planid << "\n";
        cout << "FIELD NAME CHANGED " << stack[i].fliedname << "\n";
        cout << "OLD VALUE " << stack[i].oldvalue << "\n";
        cout << "NEW VALUE" << stack[i].newvalue << "\n";
        cout << "**END OF RECENT CONSULATION UPDATES**" << "\n";
    }
}
void STdisplayplans() {
    cout << " &&& NUTURTION PLANS &&&&" << "\n";
    for (int i = 0; i < 4; i++) {
        cout << "CLIENT ID: " << Plans[i].clientid << "\n";
        cout << "PLAN ID: " << Plans[i].planid << "\n";
        cout << "DIET TYPE : " << Plans[i].diettype << "\n";
        cout << "DAILY CALORIES: " << Plans[i].daliycalories << "\n";
        cout << "*** END OF NUTURTION PLANS ***" << "\n";
    }
}

void STupdateplans() {
    int id;
    int choice;
    int index = -1;
    int newCALORIES;
    string newVALUETYPE;
    bool repeated = false;
    cout << "ENTER CLIENT ID " << "\n";
    cin >> id;
    for (int i = 0; i < 4; i++) {
        if (Plans[i].clientid == id) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        cout << "CLIENT ID NOT FOUND!!" << "\n";
        return;
    }
    cout << "CLIENT FOUND**!!" << "\n";
    cout << "##SELECT FIELD TO UPDATE## " << "\n";
    cout << "1.UPDATE THE DIET TYPE " << "\n";
    cout << "2.UPDATE THE DAILY CALORIES  " << "\n";
    cout << "Enter Your Choice" << "\n";
    cin >> choice;
    adjustment NEWUPDATE;
    NEWUPDATE.clientid = Plans[index].clientid;
    NEWUPDATE.planid = Plans[index].planid;
    switch (choice) {
    case 1:
        NEWUPDATE.fliedname = "DIET TYPE";
        cout << "CURRENT DIET TYPE: " << Plans[index].diettype << "\n";
        cout << "ENTER NEW DIET TYPE : " << "\n";
        cin.ignore();
        getline(cin, newVALUETYPE);
        for (int i = 0; i < 4; i++) {
            if (Plans[i].diettype == newVALUETYPE) {
                repeated = true;
                break;
            }
        }
        if (repeated) {
            cout << "THIS DIET TYPE ALREADY EXISTS! ENTER A DIFFERENT DIET TYPE" << "\n";
            return;
        }
        NEWUPDATE.oldvalue = Plans[index].diettype;
        NEWUPDATE.newvalue = newVALUETYPE;
        break;
    case 2:
        NEWUPDATE.fliedname = "DAILY CALORIES";
        cout << "CURRENT CALORIES: " << Plans[index].daliycalories << "\n";
        cout << "ENTER NEW VALUE FOR DAILY CALORIES : " << "\n";
        cin >> newCALORIES;
        for (int i = 0; i < 4; i++) {
            if (Plans[i].daliycalories == newCALORIES) {
                repeated = true;
                break;
            }
        }
        if (repeated) {
            cout << "THIS DAILY CALORIES VALUE ALREADY EXISTS! ENTER A DIFFERENT VALUE" << "\n";
            return;
        }
        NEWUPDATE.oldvalue = to_string(Plans[index].daliycalories);
        NEWUPDATE.newvalue = to_string(newCALORIES);
        break;

    default:
        cout << "INVALID CHOICE" << "\n";
        return;
    }
    if (STisFull()) {
        cout << "STACK IS FULL!! UPDATE CAN NOT BE ADDED" << "\n";
        return;
    }
    STpush(NEWUPDATE);
    if (choice == 1) {
        Plans[index].diettype = newVALUETYPE;
    }
    else if (choice == 2) {
        Plans[index].daliycalories = newCALORIES;
    }
    cout << "*******NUTURTION PLAN HAS BEEN UPDATED SUCESSFULLY********" << "\n";
}
int main() {
    int choice;
    do {
        cout << "===== NUTRITION CONSULTATION STACK MENU ====="<<"\n";
        cout << "1. UPDATE NUTRITION PLAN"<<"\n";
        cout << "2. DISPLAY NUTRITION PLANS" << "\n";
        cout << "3. DISPLAY LATEST ADJUSTMENT\n";
        cout << "4. DISPLAY ALL CONSULTATION UPDATES"<<"\n";
        cout << "5. UNDO LATEST ADJUSTMENT"<<"\n";
        cout << "6. DISPLAY STACK SIZE"<<"\n";
        cout << "7. EXIT"<<"\n";
        cout << "ENTER YOUR CHOICE: ";
        cin >> choice;
        switch (choice) {
        case 1:
            STupdateplans();
            break;
        case 2:
            STdisplayplans();
            break;
        case 3:
            STdisplaytop();
            break;
        case 4:
            STDisplayconsulationUPDATES();
            break;
        case 5:
            STUndoLatestAdjustment();
            break;
        case 6:
            cout << "STACK SIZE: " << size() << "\n";
            break;
        case 7:
            cout << "PROGRAM EXITED"<<"\n";
            break;
        default:
            cout << "INVALID CHOICE"<<"\n";
        }
    } while (choice != 7);
    return 0;
}
