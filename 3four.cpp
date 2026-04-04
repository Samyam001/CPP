#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

class User
{
private:
    double income;
    double expenses;
    double savings;

public:
    User()
    {
        income = 0;
        expenses = 0;
        savings = 0;
    }
    double get_Income() const
    {
        return income;
    }
    double get_expenses() const
    {
        return expenses;
    }
    double get_savings() const
    {
        return savings;
    }
    double get_Disposable_amount() const
    {
        return income - expenses - savings;
    }
    void get_data()
    {
        cout << "Enter your monthly income        : ";
        cin >> income;
        cout << "Enter your monthly expenses      :";
        cin >> expenses;
        cout << "Enter your monthly savings       :";
        cin >> savings;
    }
    void display() const
    {
        cout << "Monthly Income     : " << income << "\n";
        cout << "Monthly Expenses   : " << expenses << "\n";
        cout << "Monthly Savings    : " << savings << "\n";
        cout << "Monthly Disposible : " << get_Disposable_amount() << "\n";
    }
};

class Base_EMI
{
protected:
    double principal, annual_Rate;
    int T_Year;

public:
    Base_EMI() : principal(0), annual_Rate(0), T_Year(0) {}

    double get_Monthly_Rate() const
     { return annual_Rate / (12 * 100); }
    int get_Total_Months() const
     { return T_Year * 12; }

    virtual void get_data()
    {
        cout << "Enter Principal Amount      : ";
        cin >> principal;
        cout << "Enter Annual Interest Rate %: ";
        cin >> annual_Rate;
        cout << "Enter Tenure (Years)        : ";
        cin >> T_Year;
    }

    virtual double calculate_EMI() const = 0;
    virtual string get_Type() const = 0;

    double calculate_Total_Payment() const
    {
        return calculate_EMI() * get_Total_Months();
    }
    double calculate_Total_Intrest() const
    {
        return calculate_Total_Payment() - principal;
    }

    void display() const
    {
        cout << "\n--- " << get_Type() << " ---\n";
        cout << "Principal          : " << principal << "\n";
        cout << "Annual Interest    : " << annual_Rate << "%\n";
        cout << "Tenure             : " << T_Year << " years\n";
        cout << "Monthly EMI        : " << calculate_EMI() << "\n";
        cout << "Total Payment      : " << calculate_Total_Payment() << "\n";
        cout << "Total Interest     : " << calculate_Total_Intrest() << "\n";
    }

    void printReport(const User &userData) const
    {
        double emi = calculate_EMI();
        cout << fixed << setprecision(2);
        cout << "\n------------------------------------------------------------\n";
        cout << "           FEASIBILITY REPORT (" << get_Type() << ")\n";
        cout << "------------------------------------------------------------\n";
        cout << "Monthly Income     : " << userData.get_Income() << "\n";
        cout << "Monthly Expenses   : " << userData.get_expenses() << "\n";
        cout << "Disposable Income  : " << userData.get_Disposable_amount() << "\n";
        cout << "Monthly EMI        : " << emi << "\n";
        cout << "EMI to Income %    : " << (emi / userData.get_Income()) * 100 << "%\n";
        cout << "Max Affordable EMI : " << userData.get_Income() * 0.40 << "\n";
        cout << "------------------------------------------------------------\n";
        cout << "------------------------------------------------------------\n";
        string status = (emi > userData.get_Disposable_amount() ||
                        (emi / userData.get_Income()) > 0.40) ? "NOT Feasible"
                      : (emi / userData.get_Income()) > 0.30   ? "CAUTION"
                                                                : "Feasible";
        cout << "Feasibility        : " << status << "\n";
        cout << "Affordability      : " << (emi <= userData.get_Disposable_amount() ? "AFFORDABLE" : "NOT AFFORDABLE") << "\n";
        cout << "Savings Impact     : " << (emi <= userData.get_Income() * 0.30 ? "POSITIVE" : "NEGATIVE") << "\n";
        cout << "------------------------------------------------------------\n";
    }

    virtual ~Base_EMI() {}
};

class Cash_EMI : public Base_EMI
{
public:
    double calculate_EMI() const override
    {
        double r = get_Monthly_Rate(), factor = pow(1 + r, get_Total_Months());
        return (principal * r * factor) / (factor - 1);
    }
    string get_Type() const override
    {
        return "Cash EMI (No Discount)";
    }
};

class Card_EMI : public Base_EMI
{
public:
    Card_EMI() : Base_EMI() {}

    double calculate_EMI() const override
    {
        double discounted_Rate = annual_Rate * 0.80;
        double r = discounted_Rate / (12 * 100);
        double factor = pow(1 + r, get_Total_Months());
        return (principal * r * factor) / (factor - 1);
    }

    string get_Type() const override
    {
        return "Card EMI (20% Discount)";
    }
};

int main()
{
    cout << fixed << setprecision(2);

    User user;
    cout << "\n--- User Financial Details ---\n";
    user.get_data();
    cout << "\n";
    user.display();

    int choice;
    cout << "\n=== Choose EMI Type ===\n";
    cout << "1. Cash EMI (No Discount)\n";
    cout << "2. Card EMI (20% Discount)\n";
    cout << "Choice: ";
    cin >> choice;

    Base_EMI *loan = (choice == 2) ? (Base_EMI *)new Card_EMI() : (Base_EMI *)new Cash_EMI();

    cout << "\n--- EMI Details ---\n";
    loan->get_data();
    loan->display();
    loan->printReport(user);

    return 0;
}