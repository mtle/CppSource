#ifndef LRU_CACHE_HPP
#define LRU_CACHE_HPP
#include <iostream>
#include <list>
#include <unordered_map>

struct U
{
    size_t id;
    const char* name;
    const char* addr;
    U(size_t id_, const char* name_, const char* addr_)
    : id(id_), name(name_), addr(addr_)
    {}
};

std::ostream& operator<<(std::ostream& os, const U& u)
{
    os << "{ id: " << u.id << ", name: " << u.name << ", addr: " << u.addr << '}';
    return os;
}

template <typename K, typename V>
std::ostream& operator<<(std::ostream& os, const std::list<std::pair<K,V>>& li)
{
    for (auto& e : li)
        os << "{ k: " << e.first << ", v: " << e.second << "}\n";
    return os;
}

template <typename K, typename V>
class LRUCache
{
public:
    typedef typename std::pair<K,V> kv_type;
    typedef typename std::list<kv_type> Users;
    typedef typename Users::iterator UsersIterator;

    LRUCache(int c) : _capacity(c) {}

    bool put(const K& key, const V& value)
    {
        auto it = _cacheMap.find(key);
        if (it != _cacheMap.end())
        {
            return false;
        }
        _users.push_front({key, value});
        _cacheMap[key] = _users.begin();
        return true;
    }
    const UsersIterator get(const K& key) const
    {
        auto it = _cacheMap.find(key);

        if (it != _cacheMap.end())
        {
            //std::cout << "\nkey: " << it->first << ", value: {k: " << it->second->first << ", v: " << it->second->second << '\n';
        }
        return it->second;
    }
    bool erase(UsersIterator it)
    {
        _cacheMap.erase(it->first);
        _users.erase(it);
        return true;
    }

    void print() const
    {
        std::cout << _users;
    }

private:
    size_t _capacity;
    Users _users;
    unordered_map<K, UsersIterator> _cacheMap;
};

int test()
{
    LRUCache<size_t,U> cache(2);
    U u1{1, "one", "addr one"};
    U u2{2, "tow", "addr two"};
    cache.put(1, u1);
    cache.put(2, u2);
    cache.print();

    auto k = cache.get(1);
    std::cout << "\nkey: " << k->first << ", value: " << k->second << '\n';
    cache.erase(k);
    cache.print();

    return 0;
}

int test_lrucache()
{
    LRUCache::LRUCache<size_t, U> cache(2);
    std::vector<U> u{ {1, "one", "addr one"}, {2, "tow", "addr two"} };

    for (size_t key = 1; key < 3; ++key)
        cache.put(key, u[key - 1]);
    //cache.put(2, u2);
    cache.print();

    size_t k = 1;
    auto v = cache.get(k);
    //auto v2 = cache.get2(k);
    //std::cout << "\nkey: " << k->first << ", value: " << k->second << '\n';
    //std::cout << "Deleting k=" << k << " : " << std::boolalpha << cache.erase(k, v);
    cache.print();
}

#endif // LRU_CACHE_HPP
