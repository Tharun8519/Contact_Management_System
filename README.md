# Contact Manager

One or two sentences: what the program does.

## Compile and run


g++ -std=c++17 -Wall contacts.cpp -o contacts
./contacts


## Features

CSV load/save, damaged-file resilience, 10-digit unique phone validation, optional email, case-insensitive sorting, partial search, delete with confirmation .

## Sample run
1 Add
2 View all
3 Search
4 Delete
5 Exit
Choice: 4
Phone to delete: 0123493005
Delete Farah Verma F (0123493005)? (y/n): y
Deleted and saved.

1 Add
2 View all
3 Search
4 Delete
5 Exit
Choice: 2

Total contacts: 39
Name                      Phone         Email
--------------------------------------------------------------------
Aanya Yadav F             0123422585    aanya yadav.f@mail.example
Abhishek Kulkarni M       0123444481    abhishek kulkarni.m@mail.example
Amit Chauhan M            0123473295    amit chauhan.m@mail.example
Anjali Gupta F            0123413462    anjali gupta.f@mail.example
Arjun Desai M             0123487926    arjun desai.m@mail.example
Arnav Iyer M              0123479934    arnav iyer.m@mail.example
Dhruv Bhat M              0123492091    dhruv bhat.m@mail.example
Farhan Gupta M            0123430556    farhan gupta.m@mail.example
Gaurav Pillai M           0123471959    gaurav pillai.m@mail.example
Harini Thomas F           0123460541    harini thomas.f@mail.example
Harini Verma F            0123438886    harini verma.f@mail.example
Harsh Fernandes M         0123467044    harsh fernandes.m@mail.example
Harsh Khan M              0123411229    harsh khan.m@mail.example
Harsh Nair M              0123469789    harsh nair.m@mail.example
Harsh Patel M             0123485342    harsh patel.m@mail.example
Imran Gupta M             0123431551    imran gupta.m@mail.example
Jaya Gill F               0123487271    jaya gill.f@mail.example
Kabir Singh M             0123435561    kabir singh.m@mail.example
Karan Agarwal M           0123435715    karan agarwal.m@mail.example
Karan Khan M              0123465904    karan khan.m@mail.example
Keerthi Khan F            0123448746    keerthi khan.f@mail.example
Keerthi Menon F           0123488089    keerthi menon.f@mail.example
Kunal Joshi M             0123411100    kunal joshi.m@mail.example
Manish Nair M             0123473722    manish nair.m@mail.example
Meera Yadav F             0123452789    meera yadav.f@mail.example
Mehak Banerjee F          0123424081    mehak banerjee.f@mail.example
Mehak Das F               0123466754    mehak das.f@mail.example
Naveen Nair M             0123458709    naveen nair.m@mail.example
Neha Gill F               0123441651    neha gill.f@mail.example
Pranav Das M              0123467462    pranav das.m@mail.example
Pranav Kapoor M           0123415221    pranav kapoor.m@mail.example
Pranav Thomas M           0123464279    pranav thomas.m@mail.example
Radhika Sharma F          0123409030    radhika sharma.f@mail.example
Rohan Verma M             0123474643    rohan verma.m@mail.example
Shreya Iyer F             0123408871    shreya iyer.f@mail.example
Sneha Shah F              0123413250    sneha shah.f@mail.example
Tanvi Fernandes F         0123444264    tanvi fernandes.f@mail.example
Varun Thomas M            0123430937    varun thomas.m@mail.example
Yash Shah M               0123423090    yash shah.m@mail.example


## Tests

- **Load & table display (`contacts.txt`, `table_example.txt`)**: Loaded all 40 contacts at startup, sorted case-insensitively by name, and verified `std::setw` column alignment[cite: 6, 7, 8].

- **Damaged file (`contacts_damaged.txt`)**: Verified loading did not crash and safely skipped blank lines, missing fields, short phone numbers, and extra fields[cite: 7].

- **Add validation (`validation_test_cases.md`)**: Tested empty name, 9-digit and 11-digit phones, letters, spaces, commas, and duplicate numbers (all rejected); verified valid add saves to `contacts.txt`[cite: 6, 8, 9].

- **Search & delete (`search_and_delete_tests.md`)**: Checked all 7 search cases (name, surname, letters, phone digits, no match) and confirmed delete cancels on `n` and removes + saves on `y`[cite: 7, 8, 9].



# Validation test cases 

| # | Name | Phone | Expected |
|---|---|---|---|
| 1 | (empty) | 0123400101 | refused: name is empty |
| 2 | (only spaces) | 0123400102 | refused if you trim spaces (recommended) |
| 3 | Test Person | 012340010 | refused: 9 digits |
| 4 | Test Person | 01234001011 | refused: 11 digits |
| 5 | Test Person | 01234abcde | refused: letters in the phone number |
| 6 | Test Person | 01234 00106 | refused, or accepted after removing the space: your choice, explain it |
| 7 | Another Person | 0123413462 | refused: this number already belongs to Anjali Gupta F |
| 8 | Test Person | 0123400108 | accepted |
| 9 | Test, Person | 0123400109 | refused or the comma removed: a comma would break the file format |

## Loading a damaged file (extra)

Rename contacts_damaged.txt to contacts.txt (keep a copy of the good file) and start your program. It should load the 3 good lines,
skip the others with a warning, and not crash. The line with a 4th field may be skipped or loaded without the extra field.
---
# Search tests (with the sample contacts.txt)

Partial match: the text can appear anywhere in the name or the phone number.

| Search for | What it is | Matches (case-insensitive) | Matches (case-sensitive) |
|---|---|---|---|
| Gupta | surname | 3 | 3 |
| gupta | surname in lower case | 3 | 0 |
| arn | start of a first name, lower case | 2 | 1 |
| a | one letter | 39 | 39 |
| 9030 | last 4 digits of a phone number | 1 | 1 |
| 01234 | common start of every practice number | 40 | 40 |
| zzz | no match | 0 | 0 |

Either behaviour is fine; say in your README which one you chose. Case-insensitive search is friendlier: compare lower-case copies of both strings.

## Delete tests

1. Delete Harsh Patel M (0123485342), answer "n" to the confirmation: still 40 contacts.
2. Delete the same contact, answer "y": 39 contacts, and only Harsh Patel M is gone (check contacts.txt).
3. Close and reopen the program: still 39.
