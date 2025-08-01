#ifndef CLASSPARSER_H
#define CLASSPARSER_H

#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

// ClassParser - parses input files containing C++ class definitions
class ClassParser {
    std::string source;
    std::map<std::string, std::string> attributesWithTypes;  // Attribute name -> type
    std::map<std::string, std::tuple<std::string, std::vector<std::string>, std::string>>
        methodMetadata;  // Method name -> (return type, required attributes, original
                         // implementation)

public:
    // Load source file
    bool loadSource(const std::string& filename) {
        std::ifstream file(filename);

        if (!file) {
            std::cerr << "Error opening file: " << filename << "\n";
            return false;
        }

        source.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
        return true;
    }

    // Parse the source
    void parse() {
        std::string classBody = extractClassBody();

        if (classBody.empty()) {
            std::cerr << "No class body found.\n";
            return;
        }

        parseAttributes(classBody);
        parseMethods(classBody);
    }

    // Get attributes with their types
    const std::map<std::string, std::string>& getAttributesWithTypes() const {
        return attributesWithTypes;
    }

    // Get method metadata (method name -> (return type, required attributes, original
    // implementation))
    const std::map<std::string, std::tuple<std::string, std::vector<std::string>, std::string>>&
    getMethodMetadata() const {
        return methodMetadata;
    }

private:
    // Extract class body
    std::string extractClassBody() {
        size_t classPos = source.find("class");

        if (classPos == std::string::npos) return "";

        size_t braceOpen = source.find('{', classPos);

        if (braceOpen == std::string::npos) return "";

        int braceCount = 1;
        size_t pos = braceOpen + 1;

        while (pos < source.size() && braceCount > 0) {
            if (source[pos] == '{')
                braceCount++;
            else if (source[pos] == '}')
                braceCount--;
            pos++;
        }

        if (braceCount != 0) return "";

        return source.substr(braceOpen + 1, pos - braceOpen - 2);
    }

    // Parse attributes and their types
    void parseAttributes(const std::string& classBody) {
        std::istringstream stream(classBody);
        std::string line;

        while (std::getline(stream, line)) {
            line.erase(0, line.find_first_not_of(" \t\n\r"));
            line.erase(line.find_last_not_of(" \t\n\r") + 1);

            if (line.empty() || line.back() != ';' || line.find('(') != std::string::npos) {
                continue;
            }

            size_t commentPos = line.find("//");
            if (commentPos != std::string::npos) {
                line = line.substr(0, commentPos);
            }

            size_t equalPos = line.find('=');
            if (equalPos != std::string::npos) {
                line = line.substr(0, equalPos);
                line.erase(line.find_last_not_of(" \t") + 1);
            }

            size_t semicolon = line.find(';');
            auto beforeSemi = line.substr(0, semicolon);
            auto lastSpace = beforeSemi.find_last_of(" \t");

            if (lastSpace == std::string::npos) continue;

            std::string type = beforeSemi.substr(0, lastSpace);
            std::string attrName = beforeSemi.substr(lastSpace + 1);

            if (!attrName.empty() &&
                std::regex_match(attrName, std::regex("[a-zA-Z_][a-zA-Z0-9_]*"))) {
                attributesWithTypes[attrName] = type;
            }
        }
    }

    // Parse methods and their metadata
    void parseMethods(const std::string& classBody) {
        size_t pos = 0;

        while (pos < classBody.size()) {
            size_t parenPos = classBody.find('(', pos);
            if (parenPos == std::string::npos) break;

            size_t nameEnd = parenPos;
            size_t nameStart = classBody.rfind(' ', nameEnd - 1);

            if (nameStart == std::string::npos) {
                pos = parenPos + 1;
                continue;
            }

            std::string methodName = classBody.substr(nameStart + 1, nameEnd - nameStart - 1);
            if (methodName.empty()) continue;

            size_t returnTypeEnd = nameStart;
            size_t returnTypeStart = classBody.rfind(' ', returnTypeEnd - 1);

            std::string returnType =
                returnTypeStart != std::string::npos
                    ? classBody.substr(returnTypeStart + 1, returnTypeEnd - returnTypeStart - 1)
                    : "void";

            size_t braceOpen = classBody.find('{', parenPos);
            if (braceOpen == std::string::npos) break;

            int braceCount = 1;
            size_t methodBodyStart = braceOpen + 1;
            size_t methodBodyEnd = methodBodyStart;

            while (methodBodyEnd < classBody.size() && braceCount > 0) {
                if (classBody[methodBodyEnd] == '{')
                    braceCount++;
                else if (classBody[methodBodyEnd] == '}')
                    braceCount--;
                methodBodyEnd++;
            }

            if (braceCount != 0) break;

            std::string methodBody =
                classBody.substr(methodBodyStart, methodBodyEnd - methodBodyStart - 1);

            std::vector<std::string> usedAttrs;
            for (const auto& [attr, _] : attributesWithTypes) {
                std::string pattern = "\\b" + attr + "\\b";
                std::regex regexPattern(pattern);

                if (std::regex_search(methodBody, regexPattern)) {
                    usedAttrs.push_back(attr);
                }
            }

            methodMetadata[methodName] = {returnType, usedAttrs, methodBody};
            pos = methodBodyEnd;
        }
    }
};

#endif