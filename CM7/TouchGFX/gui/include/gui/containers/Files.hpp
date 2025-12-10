#ifndef FILES_HPP
#define FILES_HPP

#include <gui_generated/containers/FilesBase.hpp>

class Files : public FilesBase
{
public:
    Files();
    virtual ~Files() {}

    virtual void initialize();
 //   virtual void setItem(int index);

    // Change the parameter to accept a Unicode::UnicodeChar*
        void setItem(const Unicode::UnicodeChar* filename);

    //   void setText(const Unicode::UnicodeChar* text);
protected:
};

#endif // FILES_HPP
