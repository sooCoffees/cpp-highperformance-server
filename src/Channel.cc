#ifdef __linux__
#include <sys/epoll.h>
#else
#include <poll.h>
#endif

#include <Channel.h>
#include <EventLoop.h>
#include <Logger.h>

const int Channel::kNoneEvent = 0;
#ifdef __linux__
const int Channel::kReadEvent = EPOLLIN | EPOLLPRI;
const int Channel::kWriteEvent = EPOLLOUT;
#else
const int Channel::kReadEvent = POLLIN | POLLPRI;
const int Channel::kWriteEvent = POLLOUT;
#endif

// EventLoop: ChannelList Poller
Channel::Channel(EventLoop *loop, int fd)
    : loop_(loop)
    , fd_(fd)
    , events_(0)
    , revents_(0)
    , index_(-1)
    , tied_(false)
{
}

Channel::~Channel()
{
}

void Channel::tie(const std::shared_ptr<void> &obj)
{
    tie_ = obj;
    tied_ = true;
}
void Channel::update()
{
    loop_->updateChannel(this);
}

void Channel::remove()
{
    loop_->removeChannel(this);
}

void Channel::handleEvent(Timestamp receiveTime)
{
    if (tied_)
    {
        std::shared_ptr<void> guard = tie_.lock();
        if (guard)
        {
            handleEventWithGuard(receiveTime);
        }
    }
    else
    {
        handleEventWithGuard(receiveTime);
    }
}

void Channel::handleEventWithGuard(Timestamp receiveTime)
{
    LOG_INFO<<"channel handleEvent revents:"<<revents_;
#ifdef __linux__
    if ((revents_ & EPOLLHUP) && !(revents_ & EPOLLIN))
#else
    if ((revents_ & POLLHUP) && !(revents_ & POLLIN))
#endif
    {
        if (closeCallback_)
        {
            closeCallback_();
        }
    }
#ifdef __linux__
    if (revents_ & EPOLLERR)
#else
    if (revents_ & POLLERR)
#endif
    {
        if (errorCallback_)
        {
            errorCallback_();
        }
    }
#ifdef __linux__
    if (revents_ & (EPOLLIN | EPOLLPRI))
#else
    if (revents_ & (POLLIN | POLLPRI))
#endif
    {
        if (readCallback_)
        {
            readCallback_(receiveTime);
        }
    }
#ifdef __linux__
    if (revents_ & EPOLLOUT)
#else
    if (revents_ & POLLOUT)
#endif
    {
        if (writeCallback_)
        {
            writeCallback_();
        }
    }
}
