#pragma once

#include <poll.h>
#include <vector>

#include "Poller.h"
#include "Timestamp.h"

class Channel;

class PollPoller : public Poller
{
public:
    explicit PollPoller(EventLoop *loop);
    ~PollPoller() override = default;

    Timestamp poll(int timeoutMs, ChannelList *activeChannels) override;
    void updateChannel(Channel *channel) override;
    void removeChannel(Channel *channel) override;

private:
    using PollFdList = std::vector<struct pollfd>;

    void fillActiveChannels(int numEvents, ChannelList *activeChannels) const;
    PollFdList::iterator findPollFd(int fd);

    PollFdList pollfds_;
};
