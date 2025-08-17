/*
 * XMLReadOnlyParser.h
 * Created on: 10-Aug-2025
 * Author: SAMEN GANPATI
 * Below contitions must be followed to be used this XMLReadOnlyParser in good way
 * 1. XML code must be well structure and childs under parent must be unique tag otherwise it will work abnormally
 * 2. Put path as an input like "/library/section/book1/title" , dont use tag in between like "/library/section@no="1"/book@type="science"/title"
 */

#include  "appAllHeaders.h"

namespace xmlutils {
      unsigned char stringToBool(const char *str) {
              if (str == nullptr){
                 return 0;
              }  
            return (strcmp(str, "1") == 0) ? 1 : 0;
          }

          int stringToInt(const char *str) {
              if (str == nullptr){
                 return 0;
              }  
            return atoi(str);    
          }

          float stringToFloat(const char *str) {
              if (str == nullptr){
                 return 0.0f;   
              }
              return (float)atof(str); 
          }

          double stringToDouble(const char *str) {
              if (str == nullptr){
                return 0.0;
            }
            return atof(str);             
          }

          unsigned int stringToUnsignedInt(const char *str) {
                if (str == nullptr){
                    return 0;
                }

                char *endptr;
                unsigned long val = strtoul(str, &endptr, 10);  

              if (*endptr != '\0'){
                  return 0;
              }
            return (unsigned int)val;
          }
}

adcXMLNode::adcXMLNode(const char* name, adcXMLNode* p) {
    if (name)
        tagName = strdup(name);   // allocate memory for tagName
    else
        tagName = strdup("");
    tagValue = nullptr;
    parent = p;
}

adcXMLNode::~adcXMLNode() {
    if (tagName) free(tagName);
    if (tagValue) free(tagValue);

    for (auto child : children)
        delete child;
}


char* adcXMLNode::getTagName(){
    	return this->tagName;
}

char* adcXMLNode::getTagValue(){
    	return this->tagValue;
}


adcXMLNode* adcXMLNode::getChildByNamePtr(const char* name) {
          for (auto* child : this->children) {
              if (strcmp(child->getTagName(),name) == 0)
            	  return child;
          }
          return nullptr;
      }

const char* adcXMLNode::getTagAttributeValue(const char* attrName) {
          auto it = attributes.find(attrName);
          return (it != attributes.end()) ? it->second.c_str() : nullptr;
}


adcXMLNode* adcXMLNode::getFirstChildPtr() {
        return children.empty() ? nullptr : children[0];
}

adcXMLNode* adcXMLNode::getNextSiblingPtr() {
        if (!parent) return nullptr;
        for (size_t i = 0; i < parent->children.size(); ++i) {
            if (parent->children[i] == this && i + 1 < parent->children.size()) {
                return parent->children[i + 1];
            }
        }
        return nullptr;
    }

void adcXMLParser::showXMLFile(adcXMLNode* node, int indent ) {
    // Print indentation
    for (int i = 0; i < indent; i++) std::cout << "  ";

    // Print opening tag
    std::cout << "<" << node->tagName;

    // Print attributes
    for (auto& kv : node->attributes) {
        std::cout << " " << kv.first << "=\"" << kv.second << "\"";
    }

    std::cout << ">";

    // If text exists and no children, print inline
    if (node->getTagValue() && node->children.empty()) {
        std::cout << node->getTagValue();
    }

    std::cout << "\n";

    // Recursively print children
    for (auto child : node->children) {
        showXMLFile(child, indent + 1);
    }

    // Print closing tag with indentation
    for (int i = 0; i < indent; i++) std::cout << "  ";
    std::cout << "</" << node->getTagName() << ">\n";

} 

bool adcXMLParser::loadFile(const char* path, char* &outContent){
        std::ifstream file(path, std::ios::binary | std::ios::ate);
          if (!file) {
              std::cerr << "Error: Could not open file: " << path << "\n";
              outContent = nullptr;
              return false;
          }

          std::streamsize size = file.tellg();
          file.seekg(0, std::ios::beg);

          outContent = new char[size + 1]; // +1 for null terminator
          if (!file.read(outContent, size)) {
              std::cerr << "Error: Could not read file: " << path << "\n";
              delete[] outContent;
              outContent = nullptr;
              return false;
          }

          outContent[size] = '\0'; // null-terminate
          file.close();
          return true;
}


 void adcXMLParser::resetFile(char*& content) {
          if (content) {
              delete[] content;
              content = nullptr;
          }
}

std::string adcXMLParser::trim(const std::string& s) {
          size_t start = s.find_first_not_of(" \t\r\n");
          size_t end = s.find_last_not_of(" \t\r\n");
          if (start == std::string::npos) return "";
          return s.substr(start, end - start + 1);
}

      // Parse attributes from a tag into unordered_map
void adcXMLParser::parseAttributes(const std::string& tagContent, adcXMLNode* node) {
          std::istringstream iss(tagContent);
          std::string name, value;
          iss >> name; // skip tag name
          while (iss >> name) {
              size_t eq = name.find('=');
              if (eq != std::string::npos) {
                  std::string key = name.substr(0, eq);
                  std::string val = name.substr(eq + 1);
                  if (!val.empty() && val.front() == '"') {
                      if (val.back() != '"') {
                          std::string tmp;
                          while (iss >> tmp) {
                              val += " " + tmp;
                              if (tmp.back() == '"') break;
                          }
                      }
                      val = val.substr(1, val.size() - 2); // remove quotes
                  }
                  node->attributes[key] = val;
              }
          }
}

      // Parse XML string into tree
adcXMLNode* adcXMLParser::parseXML(const std::string& xml) {
          adcXMLNode* root = nullptr;
          adcXMLNode* current = nullptr;
          std::istringstream ss(xml);
          std::string line;

          while (std::getline(ss, line, '<')) {
              size_t close = line.find('>');
              if (close == std::string::npos) continue;
              std::string tag = adcXMLParser::trim(line.substr(0, close));
              std::string rest = adcXMLParser::trim(line.substr(close + 1));

              if (tag.empty()) continue;

              if (tag[0] == '/') { // closing tag
                  if (current) current = current->parent;
              } else { // opening tag or self-close
                  bool selfClose = false;
                  if (!tag.empty() && tag.back() == '/') {
                      selfClose = true;
                      tag.pop_back();
                      tag = trim(tag);
                  }

                  std::string tagName;
                  {
                      std::istringstream tss(tag);
                      tss >> tagName;
                  }

                  adcXMLNode* newNode = new adcXMLNode(tagName.c_str(), current);
                 adcXMLParser::parseAttributes(tag, newNode);

                  if (current) current->children.push_back(newNode);
                  else root = newNode;

                  if (!selfClose) {
                      current = newNode;
                      if (!rest.empty()) {
                          std::string txt = trim(rest);
                          if (!txt.empty()) {
                              current->tagValue = strdup(txt.c_str());
                          }
                      }
                  }
              }
          }
          return root;
      }

adcXMLNode* adcXMLParser::xPath(adcXMLNode* root, const char* path) {
              if (!root || !path || path[0] != '/') return nullptr;

              char pathCopy[512];
              strncpy(pathCopy, path, sizeof(pathCopy) - 1);
              pathCopy[sizeof(pathCopy) - 1] = '\0';

              char* token = strtok(pathCopy, "/"); // first token
              if (!token) return nullptr;

              // Compare root tag with first token
              if (strcmp(root->tagName, token) != 0) return nullptr;

              adcXMLNode* current = root;
              token = strtok(nullptr, "/");

              while (token) {
                  current = current->getChildByNamePtr(token);
                  if (!current) return nullptr;
                  token = strtok(nullptr, "/");
              }

              return current;
          }


