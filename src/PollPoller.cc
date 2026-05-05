#include <errno.h>
#include <poll.h>

#include <Channel.h>
#include <Logger.h>
#include <PollPoller.h>

namespace
{
const int kNew = -1;
const int kAdded = 1;
const int kDeleted = 2;
}

PollPoller::PollPoller(EventLoop *loop)
    : Poller(loop)
{
}

Timestamp PollPoller::poll(int timeoutMs, ChannelList *activeChannels)
{
    LOG_INFO << "fd total count:" << channels_.size();

    int numEvents = ::poll(pollfds_.data(), pollfds_.size(), timeoutMs);
    int saveErrno = errno;
    Timestamp now(Timestamp::now());

    if (numEvents > 0)
    {
        LOG_INFO << "events happened" << numEvents;
        fillActiveChannels(numEvents, activeChannels);
    }
    else if (numEvents == 0)
    {
        LOG_DEBUG << "timeout!";
    }
    else if (saveErrno != EINTR)
    {
        errno = saveErrno;
        LOG_ERROR << "PollPoller::poll() error!";
    }

    return now;
}

void PollPoller::updateChannel(Channel *channel)
{
    const int index = channel->index();
    const int fd = channel->fd();
    LOG_INFO << "func =>"
             << "fd" << fd << "events=" << channel->events() << "index=" << index;

    if (index == kNew || index == kDeleted)
    {
        if (index == kNew)
        {
            channels_[fd] = channel;
        }

        struct pollfd pfd;
        pfd.fd = fd;
        pfd.events = static_cast<short>(channel->events());
        pfd.revents = 0;
        pollfds_.push_back(pfd);
        channel->set_index(kAdded);
    }
    else
    {
        auto it = findPollFd(fd);
        if (it == pollfds_.end())
        {
            LOG_ERROR << "PollPoller::updateChannel() cannot find fd=" << fd;
            return;
        }

        if (channel->isNoneEvent())
        {
            pollfds_.erase(it);
            channel->set_index(kDeleted);
        }
        else
        {
            it->events = static_cast<short>(channel->events());
            it->revents = 0;
        }
    }
}

void PollPoller::removeChannel(Channel *channel)
{
    int fd = channel->fd();
    channels_.erase(fd);

    LOG_INFO << "removeChannel fd=" << fd;

    auto it = findPollFd(fd);
    if (it != pollfds_.end())
    {
        pollfds_.erase(it);
    }
    channel->set_index(kNew);
}

void PollPoller::fillActiveChannels(int numEvents, ChannelList *activeChannels) const
{
    for (const auto &pfd : pollfds_)
    {
        if (numEvents <= 0)
        {
            break;
        }

        if (pfd.revents > 0)
        {
            --numEvents;
            auto channelIt = channels_.find(pfd.fd);
            if (channelIt != channels_.end())
            {
                Channel *channel = channelIt->second;
                channel->set_revents(pfd.revents);
                activeChannels->push_back(channel);
            }
        }
    }
}

PollPoller::PollFdList::iterator PollPoller::findPollFd(int fd)
{
    for (auto it = pollfds_.begin(); it != pollfds_.end(); ++it)
    {
        if (it->fd == fd)
        {
            return it;
        }
    }
    return pollfds_.end();
}
