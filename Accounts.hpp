/** @file accounts.hpp
 *  @brief Defines account types, transactions, and the main Account class.
 */

#ifndef _ACCOUNTS_HPP_
#define _ACCOUNTS_HPP_

/******************************************** Include Part ​***************************************** */
#include <string>
#include "Calculator.hpp"

/******************************************** Macros Part ​****************************************** */
#define kMaxAudit   256  ///< Maximum number of audit records per account

typedef enum 
{
    Checking = 0,   ///< Regular checking account
    Savings         ///< Savings account with possible interest
} AccountType;

typedef enum
{
    Deposit = 0,    ///< Money deposited into the account
    Withdrawal,     ///< Money withdrawn from the account
    Fee,            ///< Fee charged to the account
    Interest        ///< Interest credited to the account
} TxKind;


typedef struct 
{
    AccountType AccountType;  ///< Type of the account
    double apr;               ///< Annual Percentage Rate (interest rate)
    long long fee_flat_cents; ///< Flat fee amount in cents
} AccountSettings;

typedef struct 
{
    TxKind kind;              ///< Type of transaction
    long long amount_cents;   ///< Transaction amount in cents
    long long timestamp;      ///< When the transaction occurred
    const char* note;         ///< Optional description or note
} TxRecord;

/******************************************** Classes Part ​***************************************** */
/**
 * @class Account
 * @brief Represents a bank account with transactions, balance, and audit history.
 *
 * This class manages individual bank account data including deposits,
 * withdrawals, fees, and interest postings. It also keeps an audit log.
 */
class Account 
{
private:
    std::string id_;                    ///< Unique identifier for the account
    AccountSettings settings_;          ///< Configuration for the account
    long long balance_cents_;           ///< Current balance in cents
    TxRecord audit_[kMaxAudit];         ///< Array storing audit/transaction logs
    int audit_count_;                   ///< Number of audit entries recorded

  /*
    * @brief: Records a transaction into the audit log.
    * @param: kind Type of transaction
    * @param: amount Transaction amount in cents
    * @param: ts Timestamp of the transaction
    * @param: note Optional note/description
  */
    void record(TxKind kind, long long amount, long long ts, const char* note);

public:
    /**
     * @brief: Constructs a new Account object
     * @param: id The account ID
     * @param: settings The account settings (type, APR, fee)
     * @param; opening_balance_cents Initial balance in cents
     */
    Account(std::string id, const AccountSettings& settings, long long opening_balance_cents)
    {
        this->id_ = id;
        this->settings_ = settings;
        this->balance_cents_ = opening_balance_cents;
        this->audit_count_ = 0;
    }

    // Getters Function [Read the Private nembers of variable]
    std::string id(void);                     ///< @return The account ID
    AccountType type(void);                   ///< @return The type of account
    double apr(void);                         ///< @return The annual interest rate (APR)
    long long balance_cents(void);            ///< @return Current balance in cents
    int audit_size(void);                     ///< @return Number of audit records
    const TxRecord* audit_data(void);         ///< @return Pointer to array of audit records

    // Public operations
    void deposit(long long amount_cents, long long ts, const char* note);           ///< Deposit money
    void withdraw(long long amount_cents, long long ts, const char* note);          ///< Withdraw money
    void charge_fee(long long fee_cents, long long ts, const char* note);           ///< Charge a fee
    void post_simple_interest(int days, int basis, long long ts, const char* note); ///< Post interest
    void apply(const TxRecord& tx);                                                 ///< Apply a custom transaction
};

#endif // _ACCOUNTS_HPP_
