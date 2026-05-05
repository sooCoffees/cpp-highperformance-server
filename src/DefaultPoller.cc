#include <stdlib.h>

#include <Poller.h>
#include <PollPoller.h>
#ifdef __linux__
#include <EPollPoller.h>
#endif

Poller *Poller::newDefaultPoller(EventLoop *loop)
{
#ifdef __linux__
    if (::getenv("MUDUO_USE_POLL"))
    {
        return new PollPoller(loop);
    }
    else
    {
        return new EPollPoller(loop);
    }
#else
    return new PollPoller(loop);
#endif
}
