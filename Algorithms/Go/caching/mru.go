package main

import (
	"container/list"
	"fmt"
)

type cacheEntry struct {
	key   string
	value int
}
type MRUCache struct {
	capacity  int
	order     *list.List
	positions map[string]*list.Element
}

func newMRUCache(capacity int) *MRUCache {
	return &MRUCache{capacity: capacity, order: list.New(), positions: make(map[string]*list.Element)}
}
func (cache *MRUCache) get(key string) (int, bool) {
	element, found := cache.positions[key]
	if !found {
		return 0, false
	}
	cache.order.MoveToBack(element)
	return element.Value.(cacheEntry).value, true
}
func (cache *MRUCache) put(key string, value int) {
	if element, found := cache.positions[key]; found {
		element.Value = cacheEntry{key, value}
		cache.order.MoveToBack(element)
		return
	}
	if cache.order.Len() == cache.capacity {
		newest := cache.order.Back()
		delete(cache.positions, newest.Value.(cacheEntry).key)
		cache.order.Remove(newest)
	}
	cache.positions[key] = cache.order.PushBack(cacheEntry{key, value})
}

func main() {
	cache := newMRUCache(2)
	cache.put("a", 1)
	cache.put("b", 2)
	cache.get("a")
	cache.put("c", 3)
	fmt.Println(cache.get("b"))
}
