# URL Shortener (C++)

A simple **URL Shortener System** built using C++ and file handling.  
It converts long URLs into short, unique links and retrieves the original URLs when needed.

##  Features
- Shortens long URLs into short unique codes  
- Retrieves original URLs  
- Displays all stored URLs  
- Data stored locally using file handling  

##  Tech Used
- **Language:** C++
- **IDE:** VS Code
- **Version Control:** Git & GitHub

##  How It Works
1. Enter a long URL to shorten it.
2. The program generates a short unique code.
3. The mapping is stored in a text file (`url_data.txt`).
4. You can retrieve or display all URLs later.

## ⚙️ Compilation
To run the program:

```bash
g++ url_shortner.cpp -o url_shortner
./url_shortner