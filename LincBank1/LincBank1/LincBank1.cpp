/* ------------------------------------------------------
CMP2811: Applied Programming Paradigms
Driver program for "LincBank" Assessment Item 2
Semester A 2024

During marking, we will use the exact same notation
as provided in the brief, so make sure you follow that guideline.

You should avoid removing parts of this driver program, but
add to it the necessary code to produce your implementation.

Good luck!
------------------------------------------------------ */
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <memory>
#include <cmath>

// Structure representing a financial transaction
struct Transaction {
	std::string type; // Type of transaction (e.g., "Deposit", "Withdrawal", "Transfer", "Creation")
	double amount;
	std::string timestamp; // Store the time as a formatted string

	// Constructor for Transaction
	Transaction(const std::string& t, double amt) : type(t), amount(amt) {
		std::time_t now = std::time(nullptr);
		timestamp = std::ctime(&now); // Get current time and convert to string
	}
};

// Abstract class for interest-earning accounts
class InterestEarning {
public:
	virtual double computeInterest(int years) = 0; // Pure virtual function
	virtual ~InterestEarning() {}  // Virtual destructor
};

// Base class for financial accounts
class Account {
public:
	virtual double withdraw(double amount, std::string transType) = 0; // Pure virtual function for withdrawal
	virtual double deposit(double amount, std::string transType) = 0; // Pure virtual function for deposit
	virtual void TransactionHistory() const = 0; // Pure virtual function to display transaction history
	virtual double getBalance() const = 0; // Pure virtual function to get account balance
	virtual void search(double amount) const = 0; // Pure virtual function to search for transactions
	virtual ~Account() {}
	std::vector<Transaction> transactions; // Vector to hold transaction history
};

// Class representing a current account
class CurrentAccount : public Account {
private:
	double balance;
	std::vector<Transaction> transactions;
	double overdraft = 500;

public:
	// Constructor for CurrentAccount
	CurrentAccount(double initialFunds) : balance(initialFunds) {
		if (initialFunds < 0) {
			throw std::invalid_argument("Initial deposit must be positive.");
		}
		transactions.emplace_back("Creation", initialFunds);
		TransactionHistory();
	}
	// Override withdraw function
	double withdraw(double amount, std::string transType) override {
		if (balance - amount < -overdraft) {
		std::cout<< "Overdraft excieded" << std::endl;
		return false;
		}

		balance -= amount;
		std::cout << "Withdraw successful, your new balance is: £" << balance << std::endl;
		transactions.emplace_back(transType, amount);
		TransactionHistory();
		return balance;
	}
	// Override deposit function
	double deposit(double amount, std::string transType) override {
		balance += amount;
		std::cout << "Deposit successful, your new balance is: £" << balance << std::endl;
		transactions.emplace_back(transType, amount);
		TransactionHistory();
		return balance;
	}
	// Override function to get balance
	double getBalance() const override {
		return balance;
	}
	// Override function to display transaction history
	void TransactionHistory() const override {
		std::cout << "Transaction history:\n";
		for (const auto& txn : transactions) {
			std::cout << txn.type << ": £" << std::setprecision(2) << std::fixed
				<< txn.amount << " on " << txn.timestamp << std::endl;
		}
	}
	// Function to search for a specific transaction by amount
	void search(double amount) const {
		bool found = false;
		for (const auto& txn : transactions) {
			if (txn.amount == amount) {
				std::cout << "Transaction found: "
					<< txn.type << ": £" << std::setprecision(2) << std::fixed
					<< txn.amount << " on " << txn.timestamp << std::endl;
				found = true;
			}
		}
		if (!found) {
			std::cout << "No transaction of that amount found." << std::endl;
		}
	}
};
// Class representing a Savings account
class SavingsAccount : public Account, public InterestEarning {
	private:
		double balance;
		std::vector<Transaction> transactions;
		const double interestRate = 0.0085; //0.85%
		

	public:
		SavingsAccount(double initialFunds) : balance(initialFunds) {
			if (initialFunds < 0) {
				throw std::invalid_argument("Initial deposit must be positive.");
			}
			transactions.emplace_back("Creation", initialFunds);
			TransactionHistory();
		}

		double withdraw(double amount, std::string transType) override {
			if (balance - amount < 0) {
				return false;
			}
			balance -= amount;
			std::cout << "Withdraw successful, your new balance is: £" << balance << std::endl;
			transactions.emplace_back(transType, amount);
			TransactionHistory();
			return balance;
		}

		double deposit(double amount, std::string transType) override {
			balance += amount;
			std::cout << "Deposit successful, your new balance is: £" << balance << std::endl;
			TransactionHistory();
			return balance;
		}

		double getBalance() const override {
			return balance;
		}
		// Compute interest function
		double computeInterest(int years) override {
			double n = 12; // Compounding monthly
			return balance * pow((1 + interestRate / n), n * years); // Calculate projected amount
		}
		void TransactionHistory() const override {
			std::cout << "Transaction history:\n";
			for (const auto& txn : transactions) {
				std::cout << txn.type << ": £" << std::setprecision(2) << std::fixed
					<< txn.amount << " on " << txn.timestamp << std::endl;
			}
		}

		void search(double amount) const {
			bool found = false;
			for (const auto& txn : transactions) {
				if (txn.amount == amount) {
					std::cout << "Transaction found: "
						<< txn.type << ": £" << std::setprecision(2) << std::fixed
						<< txn.amount << " on " << txn.timestamp << std::endl;
					found = true;
				}
			}
			if (!found) {
				std::cout << "No transaction of that amount found." << std::endl;
			}
		}
};
// Class representing a ISA Savings account
class ISASavingsAccount : public Account, public InterestEarning {
	;
private:
	double balance;
	const double interestRate = 0.0115; // 1.15%
	std::vector<Transaction> transactions;

public:
	ISASavingsAccount(double initialFunds) : balance(initialFunds) {
		if (initialFunds < 1000) {
			throw std::invalid_argument("Minimum deposit for ISA is £1,000.");
		}
		transactions.emplace_back("Creation", initialFunds);
		TransactionHistory();
	}

	double withdraw(double amount, std::string transType) override {
		if (balance - amount < 0) {
			return false;
		}
		balance -= amount;
		std::cout << "Withdraw successful, your new balance is: £" << balance << std::endl;
		transactions.emplace_back(transType, amount);
		TransactionHistory();
		return balance;
	}

	double deposit(double amount, std::string transType) override {
		balance += amount;
		std::cout << "Deposit successful, your new balance is: £" << balance << std::endl;
		TransactionHistory();
		return balance;
	}

	double getBalance() const override {
		return balance;
	}

	double computeInterest(int years) override {
		double n = 12; // Compounding monthly
		return balance * pow((1 + interestRate / n), n * years); // Calculate projected amount
	}
	void TransactionHistory() const override {

		std::cout << "Transaction history:\n";
		for (const auto& txn : transactions) {
			std::cout << txn.type << ": £" << std::setprecision(2) << std::fixed
				<< txn.amount << " on " << txn.timestamp << std::endl;
		}
	}

	void search(double amount) const {
		bool found = false;
		for (const auto& txn : transactions) {
			if (txn.amount == amount) {
				std::cout << "Transaction found: "
					<< txn.type << ": £" << std::setprecision(2) << std::fixed
					<< txn.amount << " on " << txn.timestamp << std::endl;
				found = true;
			}
		}
		if (!found) {
			std::cout << "No transaction of that amount found." << std::endl;
		}
	}
};

//void viewing(const std::vector<std::unique_ptr<Account>>& accounts) {
//	
//}

// Function to project interest for all savings accounts
void projectInterest(const std::vector<std::unique_ptr<Account>>& accounts, int years) {
	for (const auto& account : accounts) {
		if (auto savAcc = dynamic_cast<SavingsAccount*>(account.get())) {
			std::cout << "Projected balance for SavingsAccount after " << years << " years: £"
				<< std::setprecision(2) << std::fixed
				<< savAcc->computeInterest(years) << std::endl;
		}
		else if (auto ISAacc = dynamic_cast<ISASavingsAccount*>(account.get())) {
			std::cout << "Projected balance for ISASavingsAccount after " << years << " years: £"
				<< std::setprecision(2) << std::fixed
				<< ISAacc->computeInterest(years) << std::endl;
		}
	}
}
// Finds the account type
std::string AccountType(const std::unique_ptr<Account>& account) {
	if (dynamic_cast<SavingsAccount*>(account.get())) {
		return "Savings account";
	}
	else if (dynamic_cast<ISASavingsAccount*>(account.get())) {
		return "ISA Savings account";
	}
	else if (dynamic_cast<CurrentAccount*>(account.get())) {
		return "Current account";
	}
}

int main()
{
	std::locale::global(std::locale(""));
	std::vector<std::unique_ptr<Account>> accounts;
	CurrentAccount* currentAcc = nullptr; // Track the current account
	ISASavingsAccount* ISAacc = nullptr;
	std::vector <std::string> parameters;
	std::string userCommand;
	// you may also want to store a collection of opened accounts here

	std::cout << "~~~ Welcome to LincBank! ~~~\n" 
		<< "Enter options to see the options" << std::endl;
	double balance = 0;
	while (userCommand != "exit")
	{
		parameters.clear(); // clear ready for next command
		std::cout << std::endl << ">>> ";

		std::getline(std::cin, userCommand);
		char* cstr = new char[userCommand.length() + 1];
		strcpy(cstr, userCommand.c_str());
		
		char* token;
		token = strtok(cstr, " ");

		while (token != NULL)
		{
			parameters.push_back(token);
			token = strtok(NULL, " ");
		}

		// Define all commands as per the brief
		std::string command = parameters[0];

		if (command.compare("options") == 0)
		{
			std::cout << "open type initial_deposit : open a current(1), savings(2) or ISA(3) account\n"
				<< "view[index] : view balance and recent transactions\n"
				<< "withdraw sum : withdraw funds from most recently viewed account\n"
				<< "deposit sum : deposit funds into most recently viewed account\n"
				<< "transfer src dest sum : transfer funds between accounts\n"
				<< "project years : project balance forward in time\n"
				<< "exit : close this application\n"
				<< "options : view these options again" << std::endl;
			// display the various commands to the user
		}
		else if (command.compare("open") == 0)
		{
			if(parameters.size() > 2){
				double initialFunds = std::stod(parameters[2]);

				if (parameters[1] == "1") {
					if (currentAcc) {
						std::cout << "You can only open one current account." << std::endl;
					}
					else {
						accounts.push_back(std::make_unique<CurrentAccount>(initialFunds));
						currentAcc = dynamic_cast<CurrentAccount*>(accounts.back().get()); // Set currentAcc
						std::cout << "Current account opened." << std::endl;
					}
				}

				if (parameters[1] == "2") {
					accounts.push_back(std::make_unique<SavingsAccount>(initialFunds));
					std::cout << "savings account opened." << std::endl;
				}

				if (parameters[1] == "3") {
					if (!ISAacc and initialFunds >= 1000) {
						accounts.push_back(std::make_unique<ISASavingsAccount>(initialFunds));
						ISAacc = dynamic_cast<ISASavingsAccount*>(accounts.back().get()); // Set ISAacc 
						std::cout << "ISA savings account opened." << std::endl;
					}

					else if (initialFunds < 1000) {
						std::cout << "funds must be at least £1000 to open an ISA" << std::endl;
					}

					else {
						std::cout << "You can only open one ISA savings account." << std::endl;
					}
				}
			}
			else {
				std::cout << "please enter all requirements" << std::endl;
				continue;
			}
			
			// allow a user to open an account
			// e.g., Account* a = new Savings(...);
		}
		else if (command.compare("view") == 0)
		{
			
			if (accounts.empty()) {
				std::cout << "No accounts available." << std::endl;
				return 0;
			}
			std::string accountType;
				
				// Assuming 'command' contains the action and 'parameters' holds inputs
			if (parameters.size() > 1) { // Check that we have enough parameters
				int accountIndex = std::stoi(parameters[1]) - 1; // Convert to zero-based index
				if (accountIndex >= 0 && accountIndex < accounts.size()) {
					std::cout << AccountType(accounts[accountIndex]) << " | Balance: £"
						<< std::setprecision(2) << std::fixed
						<< accounts[accountIndex]->getBalance() << std::endl;
					accounts[accountIndex]->TransactionHistory();
				}
				else {
					std::cout << "Invalid account index." << std::endl;
				}
			}
			else {
				for (size_t i = 0; i < accounts.size(); ++i) {
					std::cout << AccountType(accounts[i]) << " | Balance: £"
						<< std::setprecision(2) << std::fixed
						<< accounts[i]->getBalance() << std::endl;
					accounts[i]->TransactionHistory();
				}
			}

			//viewing(accounts);
			// display an account according to an index (starting from 1)
			// alternatively, display all accounts if no index is provided
		}
		else if (command.compare("withdraw") == 0)
		{
			if (parameters.size() > 1) {
				if (currentAcc) {
					double amount = std::stod(parameters[1]);
					for (size_t i = 0; i < accounts.size(); ++i) {
						if (dynamic_cast<CurrentAccount*>(accounts[i].get())) {
							accounts[i]->withdraw(amount, "Withdraw");
							break;
						}
					}
				}
				else {
					std::cout << "no current account available" << std::endl;
				}
			}
		else {
			std::cout << "please enter all requirements" << std::endl;
			continue;
		}

			// allow user to withdraw funds from an account
		}
		else if (command.compare("deposit") == 0)
		{
			if (parameters.size() > 1) {
				if (currentAcc) {
					double amount = std::stod(parameters[1]);
					if (amount > 0) {
						double amount = std::stod(parameters[1]);
						for (size_t i = 0; i < accounts.size(); ++i) {
							if (dynamic_cast<CurrentAccount*>(accounts[i].get())) {
								accounts[i]->deposit(amount, "Deposit");
								accounts[i]->TransactionHistory();
								break;
							}
						}
					}
					else {
						std::cout << "Value must be positive, please run the command again" << std::endl;
						continue;
					}
				}
				else {
					std::cout << "no current account available";
				}
			}
			else {
				std::cout << "please enter all requirements" << std::endl;
				continue;
			}
			// allow user to deposit funds into an account
		}
		else if (command.compare("transfer") == 0)
		{
			if (parameters.size() > 3) { // Check that sufficient parameters are provided
				{
					int account1 = std::stod(parameters[1]);
					int account2 = std::stod(parameters[2]);
					double amount = std::stod(parameters[3]);

					std::string transType = "Transfer to Account " + std::to_string(account2);
					double withdrawalResult = accounts[account1 - 1]->withdraw(amount, transType);
					balance = withdrawalResult;

					if (withdrawalResult != false or balance == 0) {
						transType = "Transfer from Account " + std::to_string(account1);
						balance = accounts[account2 - 1]->deposit(amount, transType);
					}
					else {
						std::cout << "Transaction failed due to insufficient funds" << std::endl;
					}
				}
			}
			else{
				std::cout << "please enter all requirements" << std::endl;
				continue;
			}

			// allow user to transfer funds between accounts
			// i.e., a withdrawal followed by a deposit!
		}
		else if (command.compare("project") == 0)
		{
		
			int years = std::stoi(parameters[1]);
			projectInterest(accounts, years);


			// compute compound interest t years into the future
		}
		else if (command.compare("search") == 0)
		{
			if (parameters.size() > 1) { // Check that sufficient parameters are provided
				double amount = std::stod(parameters[1]); // Convert parameter to double
				for (const auto& account : accounts) { 
					account->search(amount); // Search in each account 
				}
			}
			else {
				std::cout << "Please provide an amount to search for." << std::endl;
			}
			/*allow users to search their account history for a transaction
		  (this is a stretch task)*/
		}

	}

	std::cout << "Press any key to quit...";
	std::getchar();

}


//double /*withdraw(double balance, double amount) {
//	double newBalance = balance - amount;
//	if (amount > 0 and newBalance > -500) {
//		return amount;
//	}
//	else {
//		std::cout << "no\n";
//		return 0;
//	}
//};*/

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file