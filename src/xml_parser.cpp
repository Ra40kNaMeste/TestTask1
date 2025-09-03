#include <algorithm>
#include <cstring>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <tinyxml2.h>
#include <xml_parser.h>

System XMLParser::parse(const std::string &xmlContent) {
  System system;
  tinyxml2::XMLDocument doc;
  doc.Parse(xmlContent.c_str());

  if (doc.Error()) {
    std::cerr << "XML parsing error: " << doc.Error() << std::endl;
    return system;
  }

  tinyxml2::XMLElement *systemElement = doc.FirstChildElement("System");
  if (!systemElement) {
    std::cerr << "No System element found" << std::endl;
    return system;
  }

  // Parse blocks
  tinyxml2::XMLElement *blockElement =
      systemElement->FirstChildElement("Block");
  while (blockElement) {
    Block block;
    block.BlockType = str2block_type(blockElement->Attribute("BlockType"));
    block.Name = blockElement->Attribute("Name");
    block.SID = std::stoi(blockElement->Attribute("SID"));

    // Parse P elements (parameters)
    tinyxml2::XMLElement *pElement = blockElement->FirstChildElement("P");
    while (pElement) {
      const char *paramName = pElement->Attribute("Name");
      const char *paramValue = pElement->GetText();

      if (paramName && paramValue) {
        // Skip unwanted parameters
        if (!shouldSkipParameter(paramName)) {
          block.parameters[paramName] = paramValue;
        }
      }
      pElement = pElement->NextSiblingElement("P");
    }

    // Parse Port section
    tinyxml2::XMLElement *portElement = blockElement->FirstChildElement("Port");
    if (portElement) {
      tinyxml2::XMLElement *portPElement = portElement->FirstChildElement("P");
      Port port;

      while (portPElement) {
        const char *portParamName = portPElement->Attribute("Name");
        const char *portParamValue = portPElement->GetText();

        if (portParamName && portParamValue) {
          port.Name = portParamName;
          if (std::strcmp(portParamName, "PortNumber") == 0)
            port.number = std::stoi(portParamValue);
          else if (std::strcmp(portParamName, "Name") == 0)
            port.Name = portParamValue;
        }
        portPElement = portPElement->NextSiblingElement("P");
      }
      block.portParameters.push_back(port);
    }

    system.blocks.push_back(block);
    blockElement = blockElement->NextSiblingElement("Block");
  }

  // Parse lines
  tinyxml2::XMLElement *lineElement = systemElement->FirstChildElement("Line");
  while (lineElement) {
    Line line;

    tinyxml2::XMLElement *pElement = lineElement->FirstChildElement("P");
    while (pElement) {
      const char *paramName = pElement->Attribute("Name");
      const char *paramValue = pElement->GetText();

      if (paramName && paramValue) {
        if (std::string(paramName) == "Name") {
        } else if (std::string(paramName) == "Src") {
          line.Src = str2Dst(paramValue);
        } else if (std::string(paramName) == "Dst") {
          line.branches.push_back(str2Dst(paramValue));
        }
        // Points parameter is skipped
      }
      pElement = pElement->NextSiblingElement("P");
    }

    // Parse branches
    // Parse branches
    tinyxml2::XMLElement *branchElement =
        lineElement->FirstChildElement("Branch");
    while (branchElement) {

      // Parse P elements in Branch
      tinyxml2::XMLElement *branchPElement =
          branchElement->FirstChildElement("P");
      while (branchPElement) {
        const char *branchParamName = branchPElement->Attribute("Name");
        const char *branchParamValue = branchPElement->GetText();

        if (branchParamName && branchParamValue) {
          if (std::string(branchParamName) == "Dst") {
            line.branches.push_back(str2Dst(branchParamValue));
          }
        }
        branchPElement = branchPElement->NextSiblingElement("P");
      }
      branchElement = branchElement->NextSiblingElement("Branch");
    }

    system.lines.push_back(line);
    lineElement = lineElement->NextSiblingElement("Line");
  }
  return system;
}
Dst str2Dst(const std::string &dstString) {
  Dst result;

  int targetId, port;
  if (sscanf(dstString.c_str(), "%d#%*[^:]:%d", &targetId, &port) == 2) {
    result.TargetId = targetId;
    result.Port = port;
  }

  return result;
}
BlockTypes str2block_type(const std::string &value) {
  const std::map<std::string, BlockTypes> map = {
      {"Inport", BlockTypes::Inport},
      {"Gain", BlockTypes::Gain},
      {"Outport", BlockTypes::Outport},
      {"Sum", BlockTypes::Sum},
      {"UnitDelay", BlockTypes::UnitDelay}};
  auto it = map.find(value);
  if (it == map.end())
    return BlockTypes::Unknow;
  else
    return it->second;
}
bool XMLParser::shouldSkipParameter(const std::string &paramName) {
  const std::vector<std::string> skipParams = {"Position", "Ports", "IconShape",
                                               "Points"};
  return std::find(skipParams.begin(), skipParams.end(), paramName) !=
         skipParams.end();
}
