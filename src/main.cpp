#include "PhonebookBST.h"

#include <cctype>
#include <iostream>
#include <string>

namespace
{
    std::string prompt_line(const std::string& prompt)
    {
        std::cout << prompt;
        std::string value;
        std::getline(std::cin, value);
        return value;
    }

    int read_menu_choice()
    {
        while (true)
        {
            std::string input = prompt_line("\nPhonebook Menu\n1. Add contact\n2. Search contact\n3. View all contacts\n4. Exit\nChoose an option: ");
            if (input.empty())
            {
                continue;
            }

            try
            {
                const int choice = std::stoi(input);
                if (choice >= 1 && choice <= 4)
                {
                    return choice;
                }
            }
            catch (...)
            {
            }

            std::cout << "Invalid choice. Please enter 1-4.\n";
        }
    }
}

int main()
{
    PhonebookBST phonebook;
    const std::string storage_file = "phonebook.txt";
    phonebook.load_from_file(storage_file);

    while (true)
    {
        const int choice = read_menu_choice();

        if (choice == 1)
        {
            const std::string name = prompt_line("Enter name: ");
            const std::string phone_number = prompt_line("Enter phone number: ");

            if (phonebook.insert({name, phone_number}))
            {
                phonebook.save_to_file(storage_file);
                std::cout << "Contact saved.\n";
            }
            else
            {
                std::cout << "Contact name cannot be empty.\n";
            }
        }
        else if (choice == 2)
        {
            const std::string name = prompt_line("Enter name to search: ");
            const Contact* contact = phonebook.search(name);

            if (contact)
            {
                std::cout << "Found: " << contact->name << " -> " << contact->phone_number << '\n';
            }
            else
            {
                std::cout << "Contact not found.\n";
            }
        }
        else if (choice == 3)
        {
            phonebook.display_all();
        }
        else if (choice == 4)
        {
            phonebook.save_to_file(storage_file);
            std::cout << "Goodbye.\n";
            break;
        }
    }

    return 0;
}
