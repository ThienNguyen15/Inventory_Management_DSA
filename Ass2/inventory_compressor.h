#ifndef INVENTORY_COMPRESSOR_H
#define INVENTORY_COMPRESSOR_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <utility>

#include "inventory.h"
#include "hash/xMap.h"
#include "heap/Heap.h"

/* Add before include XArrayList to Handle pair<char,int> */
// namespace std {
//     inline ostream& operator<<(ostream &os, const pair<char,int> &p) {
//       return os << p.first << ":" << p.second;
//     }
// }

#include "list/XArrayList.h"


template<int treeOrder>
class HuffmanTree {
public:
    struct HuffmanNode {
        char symbol;
        int freq;
        XArrayList<HuffmanNode*> children;

        HuffmanNode(char s, int f); //Leaf node
        HuffmanNode(int f, const  XArrayList<HuffmanNode*>& childs); //Internal node
    };

    HuffmanTree();
    ~HuffmanTree();

    void build(XArrayList<pair<char, int>>& symbolsFreqs);
    void generateCodes(xMap<char, std::string>& table);
    std::string decode(const std::string& huffmanCode);


    void printTree() const;


private:
    HuffmanNode* root;
    static void printNode(HuffmanNode* node, int depth);
};

template<int treeOrder>
class InventoryCompressor {
public:
    InventoryCompressor(InventoryManager* manager);
    ~InventoryCompressor();

    void buildHuffman();
    void printHuffmanTable();


    void printHuffmanTree() const;


    std::string productToString(const List1D<InventoryAttribute>& attributes, const std::string& name);
    std::string encodeHuffman(const List1D<InventoryAttribute>& attributes, const std::string& name);
    std::string decodeHuffman(const std::string& huffmanCode, List1D<InventoryAttribute>& attributesOutput, std::string& nameOutput);

private:
    xMap<char, std::string>* huffmanTable;
    InventoryManager* invManager;
    HuffmanTree<treeOrder>* tree;
};


#endif // INVENTORY_COMPRESSOR_H


// Huffman Leaf Node Constructor
template<int treeOrder>
HuffmanTree<treeOrder>::HuffmanNode::HuffmanNode(char s, int f)
  : symbol(s), freq(f), children()
{}

// Huffman Internal Node Constructor
template<int treeOrder>
HuffmanTree<treeOrder>::HuffmanNode::HuffmanNode(int f, const XArrayList<HuffmanNode*>& childs)
  : symbol('\0'), freq(f), children(childs)
{}

// Huffman Constructor
template <int treeOrder>
HuffmanTree<treeOrder>::HuffmanTree()
{
    root = nullptr;
}

// HuffmanTree destructor
template <int treeOrder>
void deleteTree(typename HuffmanTree<treeOrder>::HuffmanNode* node)
{
    for(int i = 0; i < node->children.size(); ++i)
        deleteTree<treeOrder>(node->children.get(i));
    delete node;
}
template <int treeOrder>
HuffmanTree<treeOrder>::~HuffmanTree()
{
    //TODO
    if(root) deleteTree<treeOrder>(root);
}

// Build Huffman tree from symbol‐frequency list
template <int treeOrder>
void HuffmanTree<treeOrder>::build(XArrayList<pair<char, int>>& symbolsFreqs)
{
    //TODO
    if(symbolsFreqs.size() == 0)
    {
        root = nullptr;
        return;
    }

    // // Sort in ascending order by ASCII character
    // XArrayList<pair<char,int>> sorted_list(symbolsFreqs);
    // int n = sorted_list.size();
    // // Bubble Sort
    // for(int i = 0; i < n; ++i)
    // {
    //     for(int j = i + 1; j < n; ++j)
    //     {
    //         if(sorted_list.get(j).first < sorted_list.get(i).first)
    //         {
    //             auto temp = sorted_list.get(i);
    //             sorted_list.get(i) = sorted_list.get(j);
    //             sorted_list.get(j) = temp;
    //         }
    //     }
    // }

    // // Create Leaf Node in Sorted Order
    // XArrayList<HuffmanNode*> list;
    // for(int i = 0; i < sorted_list.size(); ++i)
    // {
    //     std::pair<char,int> p = sorted_list.get(i);
    //     list.add(new HuffmanNode(p.first, p.second));
    // }

    XArrayList<HuffmanNode*> list;
    // Create Leaf Node
    for(int i = 0; i < symbolsFreqs.size(); ++i)
    {
        std::pair<char, int> p = symbolsFreqs.get(i);
        HuffmanNode *node = new HuffmanNode(p.first, p.second);
        list.add(node);
    }

    // (L-1) mod (treeOrder-1) = 0
    int L = list.size();
    int mod = (L - 1) % (treeOrder - 1);
    int pad_count = 0;
    if(mod != 0)
        pad_count = (treeOrder - 1) - mod;

    // Dummy Node
    for(int i = 0; i < pad_count; ++i)
        list.add(new HuffmanNode('\0', 0));

    // Sort in ascending order by ASCII character
    // Bubble Sort
    for(int i = 0; i < list.size(); ++i)
    {
        for(int j = i + 1; j < list.size(); ++j)
        {
            if(list.get(j)->freq < list.get(i)->freq || (list.get(j)->freq == list.get(i)->freq && list.get(j)->symbol < list.get(i)->symbol))
            {
                auto temp = list.get(i);
                list.get(i) = list.get(j);
                list.get(j) = temp;
            }
        }
    }

    // Combine groups
    while(list.size() > 1)
    {
        XArrayList<HuffmanNode*> tree_built;
        // Extract low freq values based on treeOrder
        for(int i = 0; i < treeOrder; ++i)
        {
            int min_pos = 0;
            for(int j = 1; j < list.size(); ++j)
            {
                if(list.get(j)->freq < list.get(min_pos)->freq)
                    min_pos = j;
            }
            tree_built.add(list.get(min_pos));
            list.removeAt(min_pos);
        }

        int sum = 0;
        for(int i = 0; i < tree_built.size(); ++i)
            sum += tree_built.get(i)->freq;

        list.add(new HuffmanNode(sum, tree_built));
    }

    root = list.get(0);
}

// Generate Huffman codes table
template <int treeOrder>
void buildCodes(typename HuffmanTree<treeOrder>::HuffmanNode* node, xMap<char,std::string>& table, const std::string& prefix)
{
    if(node->children.size() == 0)
    {
        // if(node->symbol != '\0')
        table.put(node->symbol, prefix);
        return;
    }
    else
    {
        for(int i = 0; i < node->children.size(); ++i)
        {
            char digit = (i < 10)
                       ? char('0' + i)
                       : char('a' + (i - 10));

            buildCodes<treeOrder>(node->children.get(i),table,prefix + digit);
        }
    }
}
template <int treeOrder>
void HuffmanTree<treeOrder>::generateCodes(xMap<char, std::string> &table)
{
    //TODO
    if(!root) 
        return;

    // Single‐symbol special cases
    if(root->children.empty() && root->symbol != '\0')
    {
        int d;
        if constexpr (treeOrder == 2) // Binary: code = the raw frequency
        {
            d = root->freq;
            if(d < 0) d = 0;
        }
        else // Higher-order: freq = 0 => code '0', else code = max-digit (treeOrder−1)
            d = (root->freq == 0 ? 0 : treeOrder - 1);

        char digit = (d < 10)
                   ? char('0' + d)
                   : char('a' + (d - 10));

        table.put(root->symbol, std::string(1, digit));
        return;
    }

    // Normal multi‐symbol case
    buildCodes<treeOrder>(root, table, "");
}

// Decode a Huffman‐encoded string
template <int treeOrder>
std::string HuffmanTree<treeOrder>::decode(const std::string &huffmanCode)
{
    //TODO
    if(!root) return std::string(1, '\0');

    // Single-symbol special case
    if(root->children.size() == 0)
    {
        if(huffmanCode.empty())
            return std::string(1, '\0');
        else if(huffmanCode.size() == 1)
            return std::string(1, root->symbol);
        else
            return std::string(1, '\0');
    }

    std::string output;
    HuffmanNode *current = root;
    for(char code : huffmanCode)
    {
        int index;
        if('0' <= code && code <= '9')
            index = code - '0';
        else if('a' <= code && code < 'a' + (treeOrder - 10)) 
            index = 10 + (code - 'a');
        else
            return std::string(1, '\0'); 
        if(index < 0 || index >= current->children.size())
            return std::string(1, '\0');
        current = current->children.get(index);

        //  Finish decode 1 char 
        if(current->children.size() == 0)
        {
            if(current->symbol == '\0')
                return std::string(1, '\0');
            output.push_back(current->symbol);
            current = root;
        }
    }
    if(current != root)
        return std::string(1, '\0');

    return output;
}

template<int treeOrder>
void HuffmanTree<treeOrder>::printTree() const
{
    printNode(root, 0);
}

template<int treeOrder>
void HuffmanTree<treeOrder>::printNode(HuffmanNode* node, int depth)
{
    if(!node) return;

    for(int i = 0; i < depth; ++i)
        std::cout << "  ";

    if(node->children.empty())
        std::cout << "'" << node->symbol << "':" << node->freq << "\n";
    else
    {
        std::cout << "[" << node->freq << "]\n";
        for(int i = 0; i < node->children.size(); ++i)
            printNode(node->children.get(i), depth + 1);
    }
}


// InventoryCompressor Implementation
template <int treeOrder>
InventoryCompressor<treeOrder>::InventoryCompressor(InventoryManager *manager)
{
    //TODO
    this->invManager = manager;
    huffmanTable = new xMap<char, std::string>(xMap<char, std::string>::simpleHash);
    tree         = new HuffmanTree<treeOrder>();
}

template <int treeOrder>
InventoryCompressor<treeOrder>::~InventoryCompressor()
{
    //TODO
    delete huffmanTable;
    delete tree;
}

// Build Huffman table from Inventory Data

// static inline bool isLetter(char ch)
// {
//     return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
// }
template <int treeOrder>
void InventoryCompressor<treeOrder>::buildHuffman()
{
    //TODO
    xMap<char,int> freq(xMap<char,int>::simpleHash);
    int size_list = invManager->size();
    for(int i = 0; i < size_list; ++i)
    {
        List1D<InventoryAttribute> product_attributes = invManager->getProductAttributes(i);
        std::string product_name = invManager->getProductName(i);
        std::string product_string = productToString(product_attributes, product_name);
        for(char appeared_char : product_string)
        {
            // if(!isLetter(appeared_char))
            //     continue;
            if(freq.containsKey(appeared_char))
                freq.put(appeared_char, freq.get(appeared_char) + 1);
            else
                freq.put(appeared_char, 1);
        }
    }

    XArrayList<std::pair<char,int>> syms;
    DLinkedList<char> appeared__char_list = freq.keys();

    for(char appeared_char : appeared__char_list)
        syms.add({appeared_char, freq.get(appeared_char)});

    tree->build(syms);
    tree->generateCodes(*huffmanTable);
}

template <int treeOrder>
void InventoryCompressor<treeOrder>::printHuffmanTable() {
    DLinkedList<char> keys = huffmanTable->keys();
    for(char appeared_char : keys)
        std::cout << "'" << appeared_char << "' : " << huffmanTable->get(appeared_char) << std::endl;
}

template <int treeOrder>
std::string InventoryCompressor<treeOrder>::productToString(const List1D<InventoryAttribute> &attributes, const std::string &name)
{
    //TODO
    std::ostringstream itemString;
    itemString << name << ":";
    for(int i = 0;i < attributes.size(); ++i)
    {
      if(i > 0) itemString << ", ";
      itemString << "("
                 << attributes.get(i).name << ": "
                 << std::fixed << std::setprecision(6)
                 << attributes.get(i).value
                 << ")";
    }
    return itemString.str();
}

// Encode with Huffman table
template <int treeOrder>
std::string InventoryCompressor<treeOrder>::encodeHuffman(const List1D<InventoryAttribute> &attributes, const std::string &name)
{
    //TODO
    std::string product_string = productToString(attributes, name);
    std::string code;
    for(char appeared_char : product_string)
    {
        // if(!isLetter(appeared_char)) 
        //     continue; 
        code += huffmanTable->get(appeared_char);
    }
    return code;
}

// Decode Huffman code to Attributes + Name
template <int treeOrder>
std::string InventoryCompressor<treeOrder>::decodeHuffman(const std::string &huffmanCode, List1D<InventoryAttribute> &attributesOutput, std::string &nameOutput)
{
    //TODO
    std::string decoded = tree->decode(huffmanCode);
    size_t colon = decoded.find(':');

    if(colon == std::string::npos)
    {
        nameOutput = decoded;
        attributesOutput = List1D<InventoryAttribute>();
        return decoded;
    }

    nameOutput = decoded.substr(0, colon);
    // Example: Gadget:(weight:2.500000), (voltage:12.000000)
    size_t position = colon + 1;

    while (position < decoded.size())
    {
        if(decoded[position] == ',' || decoded[position] == ' ')
        {
            ++position;
            continue;
        }

        if(decoded[position] != '(')
            break;

        size_t start = position + 1;
        size_t mid   = decoded.find(':', start);
        size_t end   = decoded.find(')', mid);

        if(mid == std::string::npos || end == std::string::npos)
            break;

        std::string attribute_name = decoded.substr(start, mid - start);
        double attribute_value     = std::stod(decoded.substr(mid + 1, end - mid - 1));

        attributesOutput.add(InventoryAttribute(attribute_name, attribute_value));
        position = end + 1;
    }

    return decoded;
}

template<int treeOrder>
void InventoryCompressor<treeOrder>::printHuffmanTree() const
{
    tree->printTree();
}
