#ifndef _CALCULATOR.HPP_
#define _CALCULATOR.HPP_
class Calculator
{
    public:
    static long long deposit(long long balance, long long amount) 
    {
        return balance + amount;
    }

    static long long withdraw(long long balance, long long amount)
    {
        return balance - amount;
    }

    static long long fee(long long balance, long long fee_amount) 
    {
        return balance - fee_amount;
    }

    static long long interest(long long balance, double apr, int days, int basis)
     {
        double fraction = (static_cast<double>(days) / basis);
        double interest_value = balance * apr * fraction;

        return static_cast<long long> (interest_value);
     }

};
#endif //_CALCULATOR.HPP_