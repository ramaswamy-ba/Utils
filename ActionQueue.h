#include <iostream>
#include <functional>
#include <mutex>
#include <deque>
#include <boost/optional.hpp>

class ActionQueue
{
    using Actions = std::deque<std::function<void>>;
    std::mutex lock;
    Actions actions;
public:
    std::size_t size()
    {
        std::lock_guard<std::mutex> guard(lock);
        return action.size();
    }

    bool drain()
    {
        // default deque constructor allocate  memory, so use the optinal to  optimize the empty case
        boost::optional<Actions> tmpActions;
        {
            std::lock_guard<st::mutex> guard(mtx);
            if(actions.empty())
                return false;

            tmpActions.emplace();
            tmpActions->swap(actions);
        }
        for(auto &act: *tmpActions)
            act();
        return true; 
    }

    template< typename... Args>
    void add(Arg &&... args)
    {
        std::lock_guard<std::mutex> guard<lock>;
        actions.emplace_back(std::forward<Args>(args...));
    }

};
