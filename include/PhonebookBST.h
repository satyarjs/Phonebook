#pragma once

#include "Contact.h"

#include <iosfwd>
#include <memory>
#include <string>

struct Node
{
    Contact contact;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    explicit Node(const Contact& c)
        : contact(c)
    {
    }
};

class PhonebookBST
{
public:
    PhonebookBST() = default;
    ~PhonebookBST() = default;

    bool insert(const Contact& contact);
    Contact* search(const std::string& name);
    const Contact* search(const std::string& name) const;
    void display_all() const;
    bool save_to_file(const std::string& filename) const;
    bool load_from_file(const std::string& filename);

private:
    std::unique_ptr<Node> root_;

    static void insert_node(std::unique_ptr<Node>& node, const Contact& contact);
    static Contact* search_node(Node* node, const std::string& name);
    static const Contact* search_node(const Node* node, const std::string& name);
    static void display_in_order(const Node* node);
    static void save_in_order(const Node* node, std::ofstream& out);
    static void clear(std::unique_ptr<Node>& node);
};
