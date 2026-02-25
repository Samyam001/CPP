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

    double getIncome() const
    {
        return income;
    }
    double getExpenses() const
    {
        return expenses;
    }
    double getSavings() const
    {
        return savings;
    }

    double getDisposableIncome() const
    {
        return income - expenses - savings;
    }

    void getData()
    {
        cout << "Enter your monthly income    : ";
        cin >> income;
        cout << "Enter your monthly expenses  : ";
        cin >> expenses;
        cout << "Enter your monthly savings   : ";
        cin >> savings;
    }

    void display() const
    {
        cout << "Monthly Income    : " << income << "\n";
        cout << "Monthly Expenses  : " << expenses << "\n";
        cout << "Monthly Savings   : " << savings << "\n";
        cout << "Disposable Income : " << getDisposableIncome() << "\n";
    }
};

class BaseEMI
{
protected:
    double principal;
    double annualRate;
    int tenureYears;

public:
    BaseEMI()
    {
        principal = 0;
        annualRate = 0;
        tenureYears = 0;
    }

    double getMonthlyRate() const
    {
        return annualRate / (12 * 100);
    }

    int getTotalMonths() const
    {
        return tenureYears * 12;
    }

    double getPrincipal() const
    {
        return principal;
    }
    double getAnnualRate() const
    {
        return annualRate;
    }
    int getTenureYears() const
    {
        return tenureYears;
    }
};

class LoanEMI : public BaseEMI
{
public:
    LoanEMI() : BaseEMI() {}

    double calculateEMI() const
    {
        double r = getMonthlyRate();
        int n = getTotalMonths();
        double factor = pow(1 + r, n);
        return (principal * r * factor) / (factor - 1);
    }

    double calculateTotalPayment() const
    {
        return calculateEMI() * getTotalMonths();
    }

    double calculateTotalInterest() const
    {
        return calculateTotalPayment() - principal;
    }

    void getData()
    {
        cout << "Enter loan amount (Principal): ";
        cin >> principal;
        cout << "Enter annual interest rate %: ";
        cin >> annualRate;
        cout << "Enter tenure (in years): ";
        cin >> tenureYears;
    }

    void display() const
    {
        cout << "Principal: " << principal << "\n";
        cout << "Annual Rate: " << annualRate << "%\n";
        cout << "Tenure: " << tenureYears << " years\n";
        cout << "Monthly EMI: " << calculateEMI() << "\n";
        cout << "Total Interest: " << calculateTotalInterest() << "\n";
        cout << "Total Payment: " << calculateTotalPayment() << "\n";
    }
};

class Decision
{
private:
    const User &userData;

    string getFeasibilityStatus(double emi) const
    {
        double ratio = emi / userData.getIncome();
        if (emi > userData.getDisposableIncome() || ratio > 0.40)
            return "NOT FEASIBLE";
        else if (ratio > 0.30)
            return "CAUTION";
        return "FEASIBLE";
    }

    string checkAffordability(double emi) const
    {
        if (emi > userData.getDisposableIncome())
            return "You cannot afford this.";
        return "You can afford this.";
    }

    string checkSavingsImpact(double emi) const
    {
        double leftover = userData.getDisposableIncome() - emi;
        if (leftover < 0)
            return "No money left after payment.";
        else if (leftover < userData.getSavings() * 0.25)
            return "Less than 25% of savings remain.";
        else if (leftover < userData.getSavings() * 0.5 && leftover >= userData.getSavings() * 0.25)
            return "Less than 50% of savings remain.";
        else if (leftover < userData.getSavings() * 0.75 && leftover >= userData.getSavings() * 0.50)
            return "50% to 75% of savings remain.";
        else
            return "More than 75% of savings remain.";
    }

    void printReport(double emi) const
    {
        cout << fixed << setprecision(2);
        cout << "\n------------------------------------------------------------\n";
        cout << "                    FEASIBILITY REPORT                     \n";
        cout << "------------------------------------------------------------\n";
        cout << "Monthly Income     : " << userData.getIncome() << "\n";
        cout << "Monthly Expenses   : " << userData.getExpenses() << "\n";
        cout << "Disposable Income  : " << userData.getDisposableIncome() << "\n";
        cout << "Monthly EMI        : " << emi << "\n";
        cout << "EMI to Income %    : " << (emi / userData.getIncome()) * 100 << "%\n";
        cout << "Max Affordable EMI : " << userData.getIncome() * 0.40 << "\n";
        cout << "------------------------------------------------------------\n";
        cout << "Feasibility        : " << getFeasibilityStatus(emi) << "\n";
        cout << "Affordability      : " << checkAffordability(emi) << "\n";
        cout << "Savings Impact     : " << checkSavingsImpact(emi) << "\n";
        cout << "------------------------------------------------------------\n";
    }

public:
    Decision(const User &u) : userData(u) {}

    void displayReport(const LoanEMI &loan) const
    {
        printReport(loan.calculateEMI());
    }

    void displayReport(double customEMI) const
    {
        printReport(customEMI);
    }
};

int main()
{
    cout << "===================================================================================================\n";
    cout << "                            EMI CALCULATOR  & ADVISOR TOOL    \n";
    cout << "===================================================================================================\n";

    User user;
    cout << "\n--- User Financial Details ---\n";
    user.getData();
    user.display();

    LoanEMI loan;
    cout << "\n--- Loan Details ---\n";
    loan.getData();
    loan.display();

    Decision decision(user);
    decision.displayReport(loan);

    return 0;
}