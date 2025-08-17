#include "appAllHeaders.h"


int main() {

	char* xmlContent = nullptr;
    
    adcXMLParser parse;

	    if (!parse.loadFile("input_file.xml", xmlContent)) {
	    	parse.resetFile(xmlContent);
	        return 1; 
	    }

    adcXMLNode* root = parse.parseXML(xmlContent);

    adcXMLNode* target = parse.xPath(root,"/machines/machine1/hardware/memory/modules");
   

    for(adcXMLNode* child = target->getFirstChildPtr();child != nullptr;child = child->getNextSiblingPtr()){
        std::cout<<"child tag : "<<child->getTagName()<<" and value "<< child->getTagAttributeValue("id")<<std::endl;
    }

    	        parse.resetFile(xmlContent);

    delete root;
    return 0;
}
