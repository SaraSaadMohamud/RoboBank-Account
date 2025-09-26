/******************************************** Include Part ***************************************** */
#include <iostream>
#include "Accounts.hpp"
#include <chrono> 
#include <thread>
/*************************************** Function Prototypes Part ********************************** */
Account createAccountFromUser();
static void CheckingAccountwithfee(void);
static void SavingsInterest(void);
static void ApplyRecords(void);
static void AuditCapacity(void);
static void Show(int count);
/******************************************** main() Part ***************************************** */
int main()
{
   int choice;

    do {
        std::cout << "\t\t\t\t Banking System Menu \n";
        std::cout << "1: Checking Account with Fee\n";
        std::cout << "2: Savings with Interest\n";
        std::cout << "3: Apply Transactions\n";
        std::cout << "4: Audit Capacity Test\n";
        std::cout << "0: Exit\n";
        std::cout << "Select option: ";
        std::cin >> choice;
        std::cout<<"Wait";
        Show(25);
        system("cls");
        switch (choice) 
        {
            case 1:
            CheckingAccountwithfee(); 
            Show(50);
            system("cls");
            break;

            case 2:
            SavingsInterest();
            Show(50);
            system("cls"); 
            break;

            case 3: 
            ApplyRecords();
            Show(50);
            system("cls"); 
            break;

            case 4: 
            AuditCapacity(); 
            Show(50);
            system("cls");
            break;

            case 0: 
            std::cout << "Exiting...\n"; 
            break;

            default: 
            std::cout << "Invalid choice!\n";
            break;
        }
        
    } while (choice != 0);

    return(0);
}

/*************************************** Function Definition Part ********************************** */

static void CheckingAccountwithfee(void)
{
    AccountSettings settings{Checking, 0.00, 150}; // $1.50 fee
    Account A("CHK-001", settings, 0);

    A.deposit(100000, 20250101100000, "deposit");

    A.withdraw(25000, 20250102120000, "withdraw");

    A.charge_fee(1500, 20250104180000, "monthly fee");

    std::cout << "Final Balance = " << A.balance_cents() << "\n";
    std::cout << "Audit size   = " << A.audit_size() << "\n";
}
static void SavingsInterest(void)
{
    AccountSettings settings{Savings, 0.05, 0}; // 5% APR
    Account S("SAV-010", settings, 500000);

    S.post_simple_interest(31, 365, 20250131235959, "interest");
    std::cout << "Final Balance = " << S.balance_cents() << "\n";
    std::cout << "Last audit entry should be Interest\n";
}
static void ApplyRecords(void)
{
    AccountSettings settings{Checking, 0.00, 150};
    Account A("CHK-002", settings, 0);

    TxRecord t1{Deposit,    100000, 20250101100000, "payroll"};
    TxRecord t2{Withdrawal, 25000,  20250102120000, "atm"};
    TxRecord t3{Fee,        1500,   20250104180000, "monthly"};
    A.apply(t1);
    A.apply(t2);
    A.apply(t3);

    std::cout << "Final Balance = " << A.balance_cents() << "\n";
    std::cout << "Audit size   = " << A.audit_size() << "\n";
}
static void AuditCapacity(void)
{
    AccountSettings settings{Checking, 0.00, 0};
    Account A("CHK-003", settings, 0);

    for (int i = 0; i < 260; i++) {
        A.deposit(1, 20250101100000 + i, "spam deposit");
    }

    std::cout << "Audit size = " << A.audit_size() 
              << " (max " << kMaxAudit << ")\n";
}

static void Show(int count)
{
    for(int i = 0 ;i<count ; i++)
    {
        std::cout<<".";
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}