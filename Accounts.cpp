/******************************************** Include Part ***************************************** */
#include "Accounts.hpp"

void Account::record(TxKind kind, long long amount, long long ts, const char* note)
{
    if (audit_count_ < kMaxAudit) 
    {
        audit_[audit_count_].kind = kind;
        audit_[audit_count_].amount_cents = amount;
        audit_[audit_count_].timestamp = ts;
        audit_[audit_count_].note = note;
        audit_count_++;
    } 
    else 
    {
        for (int i = 1; i < kMaxAudit; i++) 
        {
            audit_[i-1] = audit_[i];
        }
        audit_[kMaxAudit-1] = {kind, amount, ts, note};
    }
}


std::string Account::id(void)
{
    return(this->id_);
}
 AccountType Account::type(void)
{
    return(this->settings_.AccountType);
}
double Account::apr(void)
{
    return(this->settings_.apr);
}
long long Account::balance_cents(void)
{
    return(this->balance_cents_);
}
int Account::audit_size(void)
{
    return(this->audit_count_);
}
const TxRecord* Account::audit_data(void)
{
    return(this->audit_);
}

void Account::deposit(long long amount_cents, long long ts, const char* note )
{
    balance_cents_ = Calculator::deposit(balance_cents_,amount_cents);
    record(Deposit,amount_cents,ts,note);
}
void Account::withdraw(long long amount_cents, long long ts, const char* note )
{
    balance_cents_ = Calculator::withdraw(balance_cents_,amount_cents);
    record(Withdrawal,balance_cents_,ts,note);
}
void Account::charge_fee(long long fee_cents, long long ts, const char* note )
{
    balance_cents_ = Calculator::fee(balance_cents_,fee_cents);
    record(Fee,fee_cents,ts,note);
}
void Account::post_simple_interest(int days, int basis, long long ts,const char* note)
{
    long long insert = Calculator::interest(balance_cents_,settings_.apr,days,basis);
    balance_cents_ = Calculator::deposit(balance_cents_,insert);
    record(Interest,insert,ts,note);
}

void Account::apply(const TxRecord& tx)
{
    switch(tx.kind)
    {
        case Deposit:
        deposit(tx.amount_cents,tx.timestamp,tx.note);
        break;

        case Withdrawal:
        withdraw(tx.amount_cents,tx.timestamp,tx.note);
        break;

        case Fee:
        charge_fee(tx.amount_cents,tx.timestamp,tx.note);
        break;

        case Interest:
        deposit(tx.amount_cents,tx.timestamp,tx.note);
        break;

        default:
        break;

    }
}