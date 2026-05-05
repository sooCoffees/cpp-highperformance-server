#pragma once
#include <string.h>
#include <string>
#include "noncopyable.h"
#include "FixedBuffer.h"
class GeneralTemplate : noncopyable
{
public:
    GeneralTemplate()
        : data_(nullptr),
          len_(0)
    {}

    explicit GeneralTemplate(const char* data, int len)
        : data_(data),
          len_(len)
    {}

    const char* data_;
    int len_;
};
class LogStream : noncopyable
{
public:
    using Buffer = FixedBuffer<kSmallBufferSize>;

    void append(const char *buffer, int len)
    {
        buffer_.append(buffer, len);
    }

    const Buffer &buffer() const
    {
        return buffer_;
    }

    void reset_buffer()
    {
        buffer_.reset();
    }

    LogStream &operator<<(bool express);

    LogStream &operator<<(short number);
    LogStream &operator<<(unsigned short);
    LogStream &operator<<(int);
    LogStream &operator<<(unsigned int);
    LogStream &operator<<(long);
    LogStream &operator<<(unsigned long);
    LogStream &operator<<(long long);
    LogStream &operator<<(unsigned long long);

    LogStream &operator<<(float number);
    LogStream &operator<<(double);

    LogStream &operator<<(char str);
    LogStream &operator<<(const char *);
    LogStream &operator<<(const unsigned char *);
    LogStream &operator<<(const std::string &);
    LogStream& operator<<(const GeneralTemplate& g);
private:
    static constexpr int kMaxNumberSize = 32;

    template <typename T>
    void formatInteger(T num);

    Buffer buffer_;
};


