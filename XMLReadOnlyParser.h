/*
 * XMLReadOnlyParser.h
 * Created on: 10-Aug-2025
 * Author: SAMEN GANPATI
 * Below contitions must be followed to be used this XMLReadOnlyParser in good way
 * 1. XML code must be well structure and childs under parent must be unique tag otherwise it will work abnormally
 * 2. Put path as an input like "/library/section/book1/title" , dont use tag in between like "/library/section@no="1"/book@type="science"/title"
 */

#ifndef XMLREADONLYPARSER_H_
#define XMLREADONLYPARSER_H_

class adcXMLNode {
    public:
        char* tagName;
        char* tagValue;
        std::unordered_map<std::string, std::string> attributes;
        std::vector<adcXMLNode*> children;
        adcXMLNode* parent;

        adcXMLNode(const char* name = "", adcXMLNode* p = nullptr);
        ~adcXMLNode();
        char* getTagName();
        char* getTagValue();
        adcXMLNode* getChildByNamePtr(const char* name);
        const char* getTagAttributeValue(const char* attrName);
        adcXMLNode* getFirstChildPtr();
        adcXMLNode* getNextSiblingPtr();
};

class adcXMLParser {
    public:
        void showXMLFile(adcXMLNode* node, int indent = 0);
        bool loadFile(const char* path, char* &outContent);
        static void parseAttributes(const std::string& tagContent, adcXMLNode* node);
        static adcXMLNode* parseXML(const std::string& xml);
        void resetFile(char* &content);
        static std::string trim(const std::string& s);
        adcXMLNode* xPath(adcXMLNode* root, const char* path);
};


namespace xmlutils {
    unsigned char stringToBool(const char *str);
    int stringToInt(const char *str);
    float stringToFloat(const char *str);
    double stringToDouble(const char *str);
    unsigned int stringToUnsignedInt(const char *str);
}


#endif /* XMLREADONLYPARSER_H_ */
