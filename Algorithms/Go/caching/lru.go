package main

import (
	"container/list"
	"fmt"
)

type entry struct {
	key   string
	value int
}
type LRUCache struct {
	capacity  int
	order     *list.List
	positions map[string]*list.Element
}

func newLRUCache(capacity int) *LRUCache {
	return &LRUCache{capacity: capacity, order: list.New(), positions: make(map[string]*list.Element)}
}
func (cache *LRUCache) get(key string) (int, bool) {
	element, found := cache.positions[key]
	if !found {
		return 0, false
	}
	cache.order.MoveToBack(element)
	return element.Value.(entry).value, true
}
func (cache *LRUCache) put(key string, value int) {
	if element, found := cache.positions[key]; found {
		element.Value = entry{key, value}
		cache.order.MoveToBack(element)
		return
	}
	if cache.order.Len() == cache.capacity {
		oldest := cache.order.Front()
		delete(cache.positions, oldest.Value.(entry).key)
		cache.order.Remove(oldest)
	}
	cache.positions[key] = cache.order.PushBack(entry{key, value})
}

func main() {
	cache := newLRUCache(2)
	cache.put("a", 1)
	cache.put("b", 2)
	cache.get("a")
	cache.put("c", 3)
	fmt.Println(cache.get("b"))
}
