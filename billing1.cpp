#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

class Shopping
{
private:
    int code;
    string name;
    float price;
    float discount;

public:
    void menu();
    void administrator();
    void buyer();

    void addProduct();
    void modifyProduct();
    void deleteProduct();
    void showProducts();
    void receipt();
};

void Shopping::menu()
{
    int choice;
    string email, password;

    while(true)
    {
        cout<<"\n==============================\n";
        cout<<"  SUPERMARKET BILLING SYSTEM\n";
        cout<<"==============================\n";
        cout<<"1) Administrator\n";
        cout<<"2) Buyer\n";
        cout<<"3) Exit\n";
        cout<<"Enter choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
                cout<<"\nAdmin Login\n";

                cout<<"Email: ";
                cin>>email;

                cout<<"Password: ";
                cin>>password;

                if(email=="sujalparmar2709@gmail.com" && password=="Sujal@2709")
                    administrator();
                else
                    cout<<"Invalid Login\n";
                break;

            case 2:
                buyer();
                break;

            case 3:
                exit(0);

            default:
                cout<<"Invalid Choice\n";
        }
    }
}

void Shopping::administrator()
{
    int choice;

    while(true)
    {
        cout<<"\nAdministrator Menu\n";
        cout<<"1) Add Product\n";
        cout<<"2) Modify Product\n";
        cout<<"3) Delete Product\n";
        cout<<"4) Show Products\n";
        cout<<"5) Back\n";

        cout<<"Enter choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
                addProduct();
                break;

            case 2:
                modifyProduct();
                break;

            case 3:
                deleteProduct();
                break;

            case 4:
                showProducts();
                break;

            case 5:
                return;
        }
    }
}

void Shopping::buyer()
{
    int choice;

    while(true)
    {
        cout<<"\nBuyer Menu\n";
        cout<<"1) Buy Product\n";
        cout<<"2) Back\n";

        cout<<"Enter choice: ";
        cin>>choice;

        if(choice==1)
            receipt();
        else if(choice==2)
            return;
    }
}

void Shopping::addProduct()
{
    fstream file("database.txt", ios::in);

    if(!file)
    {
        ofstream create("database.txt");
        create<<"Code Product Price Discount\n";
        create.close();
    }

    file.close();

    ofstream file2("database.txt", ios::app);

    cout<<"Enter product code: ";
    cin>>code;

    cout<<"Enter product name: ";
    cin>>name;

    cout<<"Enter price: ";
    cin>>price;

    cout<<"Enter discount (%): ";
    cin>>discount;

    file2<<code<<" "<<name<<" "<<price<<" "<<discount<<endl;

    file2.close();

    cout<<"Product Added Successfully\n";
}

void Shopping::modifyProduct()
{
    int search;
    bool found=false;

    cout<<"Enter product code to modify: ";
    cin>>search;

    ifstream file("database.txt");
    ofstream temp("temp.txt");

    string header;
    getline(file, header);
    temp<<header<<endl;

    while(file>>code>>name>>price>>discount)
    {
        if(code==search)
        {
            cout<<"Enter new product name: ";
            cin>>name;

            cout<<"Enter new price: ";
            cin>>price;

            cout<<"Enter new discount: ";
            cin>>discount;

            found=true;
        }

        temp<<code<<" "<<name<<" "<<price<<" "<<discount<<endl;
    }

    file.close();
    temp.close();

    remove("database.txt");
    rename("temp.txt","database.txt");

    if(found)
        cout<<"Product Modified Successfully\n";
    else
        cout<<"Product Not Found\n";
}

void Shopping::deleteProduct()
{
    int search;
    bool found=false;

    cout<<"Enter product code to delete: ";
    cin>>search;

    ifstream file("database.txt");
    ofstream temp("temp.txt");

    string header;
    getline(file, header);
    temp<<header<<endl;

    while(file>>code>>name>>price>>discount)
    {
        if(code!=search)
            temp<<code<<" "<<name<<" "<<price<<" "<<discount<<endl;
        else
            found=true;
    }

    file.close();
    temp.close();

    remove("database.txt");
    rename("temp.txt","database.txt");

    if(found)
        cout<<"Product Deleted Successfully\n";
    else
        cout<<"Product Not Found\n";
}

void Shopping::showProducts()
{
    ifstream file("database.txt");

    string header;
    getline(file, header);

    cout<<"\n---------------------------------------------\n";
    cout<<"Code      Name       Price     Discount\n";
    cout<<"---------------------------------------------\n";

    while(file>>code>>name>>price>>discount)
    {
        cout<<setw(6)<<code
            <<setw(12)<<name
            <<setw(10)<<price
            <<setw(10)<<discount<<endl;
    }

    file.close();
}

void Shopping::receipt()
{
    int arrCode[100];
    int arrQty[100];
    int counter=0;
    char choice;

    showProducts();

    do
    {
        cout<<"\nEnter product code: ";
        cin>>arrCode[counter];

        cout<<"Enter quantity: ";
        cin>>arrQty[counter];

        counter++;

        cout<<"Add another product? (y/n): ";
        cin>>choice;

    }while(choice=='y');

    cout<<"\n\n================ RECEIPT ================\n";
    cout<<"Prod#  Name     Qty   Price   Amount   Amount w/Disc\n";

    float total=0;

    for(int i=0;i<counter;i++)
    {
        ifstream file("database.txt");

        string header;
        getline(file, header);

        while(file>>code>>name>>price>>discount)
        {
            if(code==arrCode[i])
            {
                float amount = price * arrQty[i];
                float finalAmount = amount - (amount * discount / 100);

                cout<<setw(5)<<code
                    <<setw(10)<<name
                    <<setw(6)<<arrQty[i]
                    <<setw(8)<<price
                    <<setw(10)<<amount
                    <<setw(12)<<finalAmount<<endl;

                total += finalAmount;
            }
        }

        file.close();
    }

    cout<<"\n---------------------------------------------\n";
    cout<<"Total Amount : "<<total<<endl;
}

int main()
{
    Shopping shop;
    shop.menu();
}
