#include <iostream>
#include <vector>
using namespace std;

class BankAccount {
    private:
        double balance;
    
    public:

        BankAccount(double n){
            balance = n;
        }
        virtual ~BankAccount() {}
        virtual void deposit(double s) = 0;
        virtual void withdraw(double l) = 0;

        double get_balance(){
            return balance;
        }
        void set_balance(double new_balance){
            balance = new_balance;
        }
     protected:
        void saving(double saving){
            double current_balance = get_balance();
            current_balance += saving;
            set_balance(current_balance);
        }
        void spending(double spend){
            double current_balance = get_balance();
            current_balance -= spend;
            set_balance(current_balance);
        }
};

class Savings_account : public BankAccount {
    public:
        Savings_account(double n) : BankAccount(n) {}

        void deposit(double s) override {
            double saving_interest = s + s * 0.2;
            saving(saving_interest);
        }
        void withdraw(double l) override {   
            spending(l);
        }
};

class Checking_account : public BankAccount {
    public:
        Checking_account(double n) : BankAccount(n) {}

        void deposit(double s) override { saving(s);}

        void withdraw(double l) override { 
           if(get_balance() - l >= -500) {
                spending(l); 
        
           }
           else {
            cout << "You have reached your credit limit" << endl;
           }
        
        }
};

int main(){

    vector<BankAccount* > accounts;
    accounts.push_back(new Savings_account(2000));
    accounts.push_back(new Checking_account(1000));
    int choice1 = 0;
    int choice2 = 0;
    int user_number = 0;
    while(true){
    cout << "What do you want to do ? " << endl;
    cout << "1 - saving account" << endl;
    cout << "2 - checking account " << endl;
    cout << "To quit press at any moment 3 " << endl;
    cin >> choice1;
    if (choice1 == 1 || choice1 == 2){
        cout << "If you want to deposit money press 1 " << endl;
        cout << "If you want to withdraw money press 2" << endl;
        cin >> choice2;

    }
    if (choice1 == 3 || choice2 == 3){
        cout << "Thank you for using Marcel Corp services we hope to see you again soon " << endl;
        break;
    }
    if(choice1 == 1){
        switch(choice2) {
            case 1:
                cout << "Choose how much money you want to deposit inside your savings account " << endl;
                cin >> user_number;
                accounts[0] -> deposit(user_number);
                cout << "Your new balance is " << accounts[0] -> get_balance() << endl;
                break;
            case 2:
                cout << "Choose how much money you want to withdraw from your savings account " << endl;
                cin >> user_number;
                accounts[0] -> withdraw(user_number);
                cout << "Your new balance is " << accounts[0] -> get_balance() << endl;
                break;
            case 3:
                cout << "Thank you for using Marcel Corp services we hope to see you again soon " << endl;
                break; 
        }
        
    }

    if(choice1 == 2) {
        switch(choice2) {
            case 1:
                cout << "Choose how much money you want to deposit in your checkings account " << endl;
                cin >> user_number;
                accounts[1] -> deposit(user_number);
                cout << "Your new balance is " << accounts[1] -> get_balance() << endl;
                break;
            case 2:
                cout << "Choose how much money you want to withdraw from your checkings account " << endl;
                cin >> user_number;
                accounts[1] -> withdraw(user_number);
                 cout << "Your new balance is " << accounts[1] -> get_balance() << endl;
                break;
             case 3:
                cout << "Thank you for using Marcel Corp services we hope to see you again soon " << endl;
                break; 
        }
    }

}
for(BankAccount* a : accounts){
    delete a;
}
    return 0;

}