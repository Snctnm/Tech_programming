#ifndef TEXT_PROCESSOR_H
#define TEXT_PROCESSOR_H

#include <string>

class TextProcessor {
private:
    std::string fileName_;

public:
    TextProcessor();
    explicit TextProcessor(const std::string& fileName);
    TextProcessor(const TextProcessor& other);
    ~TextProcessor();

    TextProcessor& operator=(const TextProcessor& other);

    const std::string& getFileName() const noexcept;
    void setFileName(const std::string& fileName);

    void processFile() const;
};

#endif
