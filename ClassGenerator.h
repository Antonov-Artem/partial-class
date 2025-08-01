#ifndef CLASSGENERATOR_H
#define CLASSGENERATOR_H

#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <tuple>
#include <vector>

class ClassGenerator {
    std::map<std::string, std::string> attributesWithTypes;
    std::map<std::string, std::tuple<std::string, std::vector<std::string>, std::string>>
        methodMetadata;

public:
    ClassGenerator(
        const std::map<std::string, std::string>& attributesWithTypes,
        const std::map<std::string, std::tuple<std::string, std::vector<std::string>, std::string>>&
            methodMetadata)
        : attributesWithTypes(attributesWithTypes), methodMetadata(methodMetadata) {}

    void generateModifiedClass(const std::string& outputPath,
                               const std::map<std::string, bool>& singleUseSetters) const {
        std::ofstream outFile(outputPath);

        if (!outFile) {
            std::cerr << "Error: Could not create output file.\n";
            return;
        }

        outFile << "#include <iostream>\n\n";
        outFile << "class MyClass {\n";

        for (const auto& [attr, type] : attributesWithTypes) {
            outFile << "    " << type << " " << attr << ";\n";
            outFile << "    bool " << attr << "_initialized = false;\n";
        }

        outFile << "\npublic:\n";

        for (const auto& [attr, type] : attributesWithTypes) {
            outFile << "    void set_" << attr << "(" << type << " value) {\n";
            if (singleUseSetters.at(attr)) {
                outFile << "        if (" << attr << "_initialized) {\n";
                outFile << "            std::cerr << \"Error: Setter for '" << attr
                        << "' is single-use.\\n\";\n";
                outFile << "            return;\n";
                outFile << "        }\n";
            }
            outFile << "        " << attr << " = value;\n";
            outFile << "        " << attr << "_initialized = true;\n";
            outFile << "    }\n\n";
        }

        for (const auto& [method, metadata] : methodMetadata) {
            const auto& [returnType, attrs, originalBody] = metadata;
            outFile << "    " << returnType << " " << method << "() {\n";
            for (const auto& attr : attrs) {
                outFile << "        if (!" << attr << "_initialized) {\n";
                outFile << "            std::cerr << \"Error: Cannot call method '" << method
                        << "' as attribute '" << attr << "' is not initialized.\\n\";\n";
                if (returnType != "void") {
                    outFile << "            return {};\n";
                } else {
                    outFile << "            return;\n";
                }
                outFile << "        }\n";
            }
            outFile << "        " << originalBody << "\n";
            outFile << "    }\n\n";
        }

        outFile << "};\n";
        std::cout << "Modified class written to '" << outputPath << "'.\n";
    }
};

#endif