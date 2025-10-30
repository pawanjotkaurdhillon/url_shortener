#include <iostream>
#include <unordered_map>
#include <string>
#include <functional>  // for std::hash
#include <fstream>     // for file handling
#include <sstream>

using namespace std;

class URLShortener {
private:
    unordered_map<string, string> shortToLong;  // Hash table for mapping
    const string baseURL = "http://short.ly/";  // Base short URL
    const string fileName = "url_data.txt";     // Data storage file

    // Function to generate a short code (6 chars) using hashing
    string generateShortCode(const string& longURL) {
        hash<string> hasher;
        size_t hashValue = hasher(longURL);
        string code = to_string(hashValue);
        return code.substr(0, 6);  // Use first 6 digits as short code
    }

    // Save mappings to file
    void saveToFile() {
        ofstream out(fileName);
        if (!out.is_open()) {
            cerr << "Error: Could not open file for saving!" << endl;
            return;
        }

        for (auto& pair : shortToLong) {
            out << pair.first << " " << pair.second << "\n";
        }

        out.close();
    }

    // Load mappings from file
    void loadFromFile() {
        ifstream in(fileName);
        if (!in.is_open()) {
            // No file yet, start fresh
            return;
        }

        string code, longURL;
        while (in >> code) {
            getline(in, longURL);
            if (!longURL.empty() && longURL[0] == ' ')
                longURL = longURL.substr(1);  // Remove extra space
            shortToLong[code] = longURL;
        }

        in.close();
    }

public:
    // Constructor (loads existing data)
    URLShortener() {
        loadFromFile();
    }

    // Shorten a long URL
    string shortenURL(const string& longURL) {
        string code = generateShortCode(longURL);
        shortToLong[code] = longURL;
        saveToFile();  // Save each time a new URL is added
        return baseURL + code;
    }

    // Retrieve original URL from short link
    string getOriginalURL(const string& shortURL) {
        string code = shortURL.substr(baseURL.length());
        if (shortToLong.find(code) != shortToLong.end()) {
            return shortToLong[code];
        } else {
            return "Error: Short URL not found!";
        }
    }

    // Display all stored URLs
    void displayAll() {
        cout << "\n--- Stored URLs ---\n";
        for (auto& pair : shortToLong) {
            cout << baseURL + pair.first << "  ->  " << pair.second << endl;
        }
    }
};

int main() {
    URLShortener shortener;
    int choice;
    string url, shortURL;

    while (true) {
        cout << "\n=================================\n";
        cout << "       URL Shortener System       \n";
        cout << "=================================\n";
        cout << "1. Shorten a new URL\n";
        cout << "2. Retrieve original URL\n";
        cout << "3. Display all stored URLs\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // Clear newline from buffer

        switch (choice) {
            case 1:
                cout << "Enter the long URL: ";
                getline(cin, url);
                cout << "Shortened URL: " << shortener.shortenURL(url) << endl;
                break;

            case 2:
                cout << "Enter the short URL: ";
                getline(cin, shortURL);
                cout << "Original URL: " << shortener.getOriginalURL(shortURL) << endl;
                break;

            case 3:
                shortener.displayAll();
                break;

            case 4:
                cout << "Exiting... Goodbye!\n";
                return 0;

            default:
                cout << "Invalid choice! Please try again.\n";
        }
    }

    return 0;
}