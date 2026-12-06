#include <iostream>
using namespace std;
struct Payment{
    int pensionerid;
    int month;
    int year;
    double amount;
};
class Pensioner{
    private:
        int pensionerid;
        string name;
        int age;
        double monthlypen;
        bool isactive;
    public:
        void registerPensioner();
        void displayPensioner();
        void updatePension();
};
class PensionOffice{
    private:
        Payment paymenst[500];
        int paymentCount;
    public:
        void addPayment();
        void readPayment();
        void displayPayment();
        void statement(int id,int month,int year);
        void statemetn(int id,int startMonth,int startYear,int endMonth, int endYear);

};
void Pensioner::registerPensioner(){
    cout<<"Enter your pension id: "<<endl;
    cin>>pensionerid;
    cout<<"Enter your name: "<<endl;
    cin>>name;
    cout<<"Enter your age: "<<endl;
    cin>>age;
    cout<<"Enter your monthly pension: "<<endl;
    cin>>monthlypen;
    isactive=true;
}