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
    double principal;
    double annual_Rate;
    int T_Year;

public:
    Base_EMI()
    {
        principal = 0;
        annual_Rate = 0;
        T_Year = 0;
    }
    double get_Monthly_Rate() const
    {
        return annual_Rate / (12 * 100);
    }
    int get_Total_Months() const
    {
        return T_Year * 12;
    }
    double get_Principle() const
    {
        return principal;
    }
    double get_Annual_Rate() const
    {
        return annual_Rate;
    }
    double get_Tenure_Rate() const
    {
        return T_Year;
    }
};

class EMI : public Base_EMI
{
public:
    double calculate_EMI() const
    {
        double r = get_Monthly_Rate();
        double N_o_m = get_Total_Months();
        double factor = pow(1 + r, N_o_m);
        return (principal * r * factor) / (factor - 1);
    }

    double calculate_Total_Payment() const
    {
        return calculate_EMI() * get_Total_Months();
    }

    double calculate_Total_Intrest() const
    {
        return calculate_Total_Payment() - principal;
    }

    void get_data()
    {
        cout << "Enter the Principle amount         : ";
        cin >> principal;
        cout << "Enter the Annual Intrest Rate %    : ";
        cin >> annual_Rate;
        cout << "Enter the Tenure Year              : ";
        cin >> T_Year;
    }
    void display() const
    {
        cout << "Principle          : " << principal << "\n";
        cout << "Annual Intrest Rate: " << annual_Rate << "%\n";
        cout << "Tenure             : " << T_Year << "years\n";
        cout << "Monthly EMI        : " << calculate_EMI() << "\n";
        cout << "Total Payment      : " << calculate_Total_Payment() << "\n";
        cout << "Total Interest     : " << calculate_Total_Intrest() << "\n";
    }
};

class Decision
{
private:
    const User &userData; // user reads
    
    string get_Fesability_Status(double emi) const
    {
        double ratio = emi / userData.get_Income();
        if (emi > userData.get_Disposable_amount() || ratio > 0.40)
            return "Not Fesible";
        else if (ratio > 0.30)
            return "CAUTION";
        return "Feasible";
    }

    string check_affordability(double emi) const
    {
        if (emi > userData.get_Disposable_amount())
            return "Is Not Affordable";
        return "Affordable";
    }

    string saving_impact(double emi) const
    {
        double leftover = userData.get_Disposable_amount() - emi;
        if (leftover < 0)
            return "No money left after payment";
        else if (leftover < userData.get_savings() * 0.25)
            return "Less than 25% of savings remain";
        else if (leftover > userData.get_savings() * 0.25 && leftover < userData.get_savings() * 0.50)
            return "Less than 50% of savings remain";
        else if (leftover > userData.get_savings() * 0.50 && leftover < userData.get_savings() * 0.75)
            return "More than 50% of savings remain";
        else
            return "More than 75% of savings remain";
    }
    void printReport(double emi) const
    {
        cout << fixed << setprecision(2);
        cout << "\n------------------------------------------------------------\n";
        cout << "                    FEASIBILITY REPORT                     \n";
        cout << "------------------------------------------------------------\n";
        cout << "Monthly Income     : " << userData.get_Income() << "\n";
        cout << "Monthly Expenses   : " << userData.get_expenses() << "\n";
        cout << "Disposable Income  : " << userData.get_Disposable_amount() << "\n";
        cout << "Monthly EMI        : " << emi << "\n";
        cout << "EMI to Income %    : " << (emi / userData.get_Income()) * 100 << "%\n";
        cout << "Max Affordable EMI : " << userData.get_Income() * 0.40 << "\n";
        cout << "------------------------------------------------------------\n";
        cout << "Feasibility        : " << get_Fesability_Status(emi) << "\n";
        cout << "Affordability      : " << check_affordability(emi) << "\n";
        cout << "Savings Impact     : " << saving_impact(emi) << "\n";
        cout << "------------------------------------------------------------\n";
    }

public:
    Decision(const User &u) : userData(u) {} 
    //                       userdata member variable
    // constructor // recives data from user at the creation   also autoexe
                                                                                      // userData is a const reference
    void displayReport(const EMI &loan) const
    {
        printReport(loan.calculate_EMI());                            
    //        
    // send info of the calculate emi                                                                                                                                                                  // sends to the private
    }                                                                 
};

int main()
{
    User user;
    cout << "\n--- User Financial Details ---\n";
    user.get_data();
    cout << "\n--------------------------------\n";
    user.display();
    cout << "\n--------------------------------\n";

    EMI emi;
    cout << "\n--- EMI detailes ---\n";
    emi.get_data();
    cout << "\n--------------------------------\n";
    emi.display();
    cout << "\n--------------------------------\n";

    Decision decision(user);
    decision.displayReport(emi);

    return 0;
};