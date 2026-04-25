OOP Banking Management System (C++)

A console-based banking application designed to demonstrate Object-Oriented Programming (OOP) architectures in C++.

Key OOP Concepts Implemented
- Inheritance: Established a hierarchical relationship between a base `BankAccount` and specialized `SavingsAccount` types.
- Dynamic Polymorphism: Utilized `virtual` functions and smart pointers (`std::unique_ptr`) to enable runtime method overriding, allowing for different banking behaviors (like interest calculation) under a single interface.
- Encapsulation: Enforced strict data hiding using `private` and `protected` access modifiers to ensure the integrity of financial data.
- Memory Management: Leveraged Modern C++ smart pointers to ensure memory safety and prevent leaks.

Technical Features
- Savings Logic: Automatic interest calculation on deposits for Savings accounts.
- Business Rules: Minimum balance enforcement for withdrawals on specific account types.
- Robust Validation: Comprehensive input checking to prevent negative transactions or overdrafts.

Project Structure
- `/src`: Contains the primary source code (`system.cpp`).
- `bankingSystem.sln`: Visual Studio solution for building and debugging.

 How to Run
1. Open the `.sln` file in Visual Studio.
2. Compile and run (F5).
3. Choose between a Standard or Savings account to see polymorphism in action.