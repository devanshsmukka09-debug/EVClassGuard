# EVClassGuard

### An LLVM-Based Object-Oriented Electric Vehicle Software Analyzer

## 1. Introduction
EVClassGuard is a web-based C++ static-analysis prototype developed using LLVM. It analyzes EV-related software components and displays structural analysis results through a web application.

## 2. Project Modules
- Battery Management System
- Electric Motor Control System
- Electric Vehicle Charging System

## 3. Technologies Used
- C++
- LLVM
- Clang
- Python Flask
- HTML, CSS and JavaScript
- Ubuntu Linux

## 4. Features
- Identifies functions in LLVM Intermediate Representation.
- Detects virtual table-related symbols.
- Identifies OOP-related structures.
- Classifies Battery, Motor and Charger-related methods using name patterns.
- Displays analysis results through a web interface.

## 5. Project Architecture
C++ Source Code → Clang Compiler → LLVM IR → Custom EVClassGuard Pass → Analysis Report → Web Application

## 6. Project Structure
- `llvm-pass/` – Custom LLVM pass source code.
- `test-programs/` – Battery, Motor and Charger C++ programs.
- `backend/` – Flask backend and frontend files.

## 7. How to Run
1. Install the required LLVM, Clang, CMake and Python dependencies.
2. Build the custom LLVM pass.
3. Activate the Python virtual environment.
4. Start the Flask application.
5. Open `http://127.0.0.1:5000` in your browser.

## 8. Future Enhancements
- Advanced EV software validation.
- Battery voltage and temperature checks.
- Memory management analysis.
- Improved class hierarchy analysis.
- Detailed reports and analysis history.

## 9. Disclaimer
EVClassGuard is an academic static-analysis prototype. Its current analysis is structural and name-based. It is not a vehicle safety validation or certification system.
