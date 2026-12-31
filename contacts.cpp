// Contact manager (C++17)
// Compile: g++ -std=c++17 -Wall -Wextra contacts.cpp -o contacts
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

struct Contact {
    std::string name;
    std::string phone;   // exactly 10 digits
    std::string email;
};

const std::string FILE_NAME = "contacts.txt";

std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

std::string toLower(std::string s) {
    for (char& ch : s) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return s;
}

bool isValidPhone(const std::string& phone) {
    if (phone.size() != 10) return false;
    for (unsigned char ch : phone) {
        if (!std::isdigit(ch)) return false;
    }
    return true;
}

bool phoneExists(const std::vector<Contact>& contacts, const std::string& phone, int skipIndex = -1) {
    for (size_t i = 0; i < contacts.size(); ++i) {
        if (static_cast<int>(i) == skipIndex) continue;
        if (contacts[i].phone == phone) return true;
    }
    return false;
}

bool isValidContact(const Contact& c, const std::vector<Contact>& existing, int skipIndex = -1) {
    if (trim(c.name).empty()) return false;
    if (c.name.find(',') != std::string::npos) return false;
    if (c.phone.find(',') != std::string::npos) return false;
    if (c.email.find(',') != std::string::npos) return false;
    if (!isValidPhone(c.phone)) return false;
    if (phoneExists(existing, c.phone, skipIndex)) return false;
    return true;
}

std::vector<Contact> loadContacts(const std::string& fileName) {
    std::vector<Contact> contacts;
    std::ifstream in(fileName);
    if (!in.is_open()) {
        std::cerr << "Warning: could not open " << fileName << ". Starting with empty list.\n";
        return contacts;
    }

    std::string line;
    int lineNum = 0;
    while (std::getline(in, line)) {
        ++lineNum;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (trim(line).empty()) {
            continue; // skip blank lines safely
        }

        std::stringstream ss(line);
        Contact c;
        std::string extra;

        if (!std::getline(ss, c.name, ',') ||
            !std::getline(ss, c.phone, ',') ||
            !std::getline(ss, c.email, ',')) {
            std::cerr << "Skipped malformed line " << lineNum << " in " << fileName << "\n";
            continue;
        }
        if (std::getline(ss, extra)) {
            std::cerr << "Skipped line " << lineNum << " (extra fields) in " << fileName << "\n";
            continue;
        }

        c.name = trim(c.name);
        c.phone = trim(c.phone);
        c.email = trim(c.email);

        if (!isValidContact(c, contacts)) {
            std::cerr << "Skipped invalid/duplicate contact on line " << lineNum << " in " << fileName << "\n";
            continue;
        }

        contacts.push_back(c);
    }
    return contacts;
}

bool saveContacts(const std::string& fileName, const std::vector<Contact>& contacts) {
    std::ofstream out(fileName);
    if (!out.is_open()) {
        std::cerr << "Error: could not write to " << fileName << "\n";
        return false;
    }
    for (const auto& c : contacts) {
        out << c.name << ',' << c.phone << ',' << c.email << '\n';
    }
    return static_cast<bool>(out);
}

void showAll(std::vector<Contact> contacts) {
    std::sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
        std::string la = toLower(a.name);
        std::string lb = toLower(b.name);
        if (la != lb) return la < lb;
        return a.phone < b.phone;
    });

    std::cout << "\nTotal contacts: " << contacts.size() << "\n";
    std::cout << std::left
              << std::setw(26) << "Name"
              << std::setw(14) << "Phone"
              << "Email\n";
    std::cout << std::string(68, '-') << "\n";
    for (const auto& c : contacts) {
        std::cout << std::left
                  << std::setw(26) << c.name
                  << std::setw(14) << c.phone
                  << c.email << "\n";
    }
    std::cout << "\n";
}

std::vector<Contact> search(const std::vector<Contact>& contacts, const std::string& text) {
    std::vector<Contact> matches;
    std::string needleLower = toLower(trim(text));
    std::string needlePhone = trim(text);
    for (const auto& c : contacts) {
        bool nameMatch = toLower(c.name).find(needleLower) != std::string::npos;
        bool phoneMatch = !needlePhone.empty() && c.phone.find(needlePhone) != std::string::npos;
        bool emailMatch = toLower(c.email).find(needleLower) != std::string::npos;
        if (nameMatch || phoneMatch || emailMatch) {
            matches.push_back(c);
        }
    }
    return matches;
}

std::string promptLine(const std::string& label) {
    std::cout << label;
    std::string s;
    if (!std::getline(std::cin, s)) {
        return "";
    }
    return s;
}

int main() {
    std::cout << "Contact manager (" << FILE_NAME << ")\n";
    std::vector<Contact> contacts = loadContacts(FILE_NAME);
    std::cout << "Loaded " << contacts.size() << " contacts.\n";

    while (true) {
        std::cout << "\n1 Add\n"
                  << "2 View all\n"
                  << "3 Search\n"
                  << "4 Delete\n"
                  << "5 Exit\n"
                  << "Choice: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1-5.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            Contact c;
            c.name = trim(promptLine("Name: "));
            if (c.name.empty() || c.name.find(',') != std::string::npos) {
                std::cout << "Invalid name (cannot be empty or contain commas).\n";
                continue;
            }

            c.phone = trim(promptLine("Phone (10 digits): "));
            if (!isValidPhone(c.phone)) {
                std::cout << "Invalid phone (must be exactly 10 digits, no spaces/letters/commas).\n";
                continue;
            }
            if (phoneExists(contacts, c.phone)) {
                std::cout << "Duplicate phone number. Contact not added.\n";
                continue;
            }

            c.email = trim(promptLine("Email (optional): "));
            if (c.email.find(',') != std::string::npos) {
                std::cout << "Invalid email (cannot contain commas).\n";
                continue;
            }

            contacts.push_back(c);
            if (saveContacts(FILE_NAME, contacts)) {
                std::cout << "Contact added and saved.\n";
            }
        } else if (choice == 2) {
            showAll(contacts);
        } else if (choice == 3) {
            std::string query = promptLine("Search query: ");
            std::vector<Contact> matches = search(contacts, query);
            std::cout << "Matches: " << matches.size() << "\n";
            for (const auto& m : matches) {
                std::cout << "  " << m.name << " | " << m.phone << " | " << m.email << "\n";
            }
        } else if (choice == 4) {
            std::string phone = trim(promptLine("Phone to delete: "));
            int foundIdx = -1;
            for (size_t i = 0; i < contacts.size(); ++i) {
                if (contacts[i].phone == phone) {
                    foundIdx = static_cast<int>(i);
                    break;
                }
            }
            if (foundIdx == -1) {
                std::cout << "Contact not found.\n";
                continue;
            }

            std::cout << "Delete " << contacts[foundIdx].name << " (" << contacts[foundIdx].phone << ")? (y/n): ";
            std::string confirm = toLower(trim(promptLine("")));
            if (confirm == "y" || confirm == "yes") {
                contacts.erase(contacts.begin() + foundIdx);
                if (saveContacts(FILE_NAME, contacts)) {
                    std::cout << "Deleted and saved.\n";
                }
            } else {
                std::cout << "Delete cancelled.\n";
            }
        } else if (choice == 5) {
            break;
        } else {
            std::cout << "Invalid choice. Enter 1-5.\n";
        }
    }

    return 0;
}
