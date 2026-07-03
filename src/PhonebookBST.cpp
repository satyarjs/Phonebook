#include "PhonebookBST.h"

#include <fstream>
#include <iostream>
#include <utility>

bool PhonebookBST::insert(const Contact& contact)
{
    if (contact.name.empty())
    {
        return false;
    }

    insert_node(root_, contact);
    return true;
}

Contact* PhonebookBST::search(const std::string& name)
{
    return search_node(root_.get(), name);
}

const Contact* PhonebookBST::search(const std::string& name) const
{
    return search_node(root_.get(), name);
}

void PhonebookBST::display_all() const
{
    if (!root_)
    {
        std::cout << "No contacts found.\n";
        return;
    }

    display_in_order(root_.get());
}

bool PhonebookBST::save_to_file(const std::string& filename) const
{
    std::ofstream out(filename);
    if (!out)
    {
        return false;
    }

    save_in_order(root_.get(), out);
    return true;
}

bool PhonebookBST::load_from_file(const std::string& filename)
{
    std::ifstream in(filename);
    if (!in)
    {
        return false;
    }

    clear(root_);

    std::string line;
    while (std::getline(in, line))
    {
        if (line.empty())
        {
            continue;
        }

        const std::size_t separator = line.find('|');
        if (separator == std::string::npos)
        {
            continue;
        }

        Contact contact;
        contact.name = line.substr(0, separator);
        contact.phone_number = line.substr(separator + 1);

        if (!contact.name.empty())
        {
            insert(contact);
        }
    }

    return true;
}

void PhonebookBST::insert_node(std::unique_ptr<Node>& node, const Contact& contact)
{
    if (!node)
    {
        node = std::make_unique<Node>(contact);
        return;
    }

    if (contact.name < node->contact.name)
    {
        insert_node(node->left, contact);
    }
    else if (contact.name > node->contact.name)
    {
        insert_node(node->right, contact);
    }
    else
    {
        node->contact.phone_number = contact.phone_number;
    }
}

Contact* PhonebookBST::search_node(Node* node, const std::string& name)
{
    if (!node)
    {
        return nullptr;
    }

    if (name < node->contact.name)
    {
        return search_node(node->left.get(), name);
    }

    if (name > node->contact.name)
    {
        return search_node(node->right.get(), name);
    }

    return &node->contact;
}

const Contact* PhonebookBST::search_node(const Node* node, const std::string& name)
{
    if (!node)
    {
        return nullptr;
    }

    if (name < node->contact.name)
    {
        return search_node(node->left.get(), name);
    }

    if (name > node->contact.name)
    {
        return search_node(node->right.get(), name);
    }

    return &node->contact;
}

void PhonebookBST::display_in_order(const Node* node)
{
    if (!node)
    {
        return;
    }

    display_in_order(node->left.get());
    std::cout << "Name: " << node->contact.name << ", Phone: " << node->contact.phone_number << '\n';
    display_in_order(node->right.get());
}

void PhonebookBST::save_in_order(const Node* node, std::ofstream& out)
{
    if (!node)
    {
        return;
    }

    save_in_order(node->left.get(), out);
    out << node->contact.name << '|' << node->contact.phone_number << '\n';
    save_in_order(node->right.get(), out);
}

void PhonebookBST::clear(std::unique_ptr<Node>& node)
{
    node.reset();
}
