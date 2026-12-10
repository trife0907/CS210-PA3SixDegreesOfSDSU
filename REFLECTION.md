### 1. The [] trap. indexOf uses count and at. Say someone changed it to return index [name];. What would your program do when a user types a name that is not in the network? Be specific about what happens to index_.
If someone changed it to **return index_[name]**, it wouldn't fail, but instead it would silently add that name to the
hashmap with the default value 0. **index_** now stores a fake key that shouldn't be there.

### 2. Two shortest paths. Kai and Nia have two different shortest paths in the sample network. Which one does your program print? Explain why, using what you know about addEdge and BFS.
The program prints Kai-Luz-Milo-Nia. In sdsu_network.txt, the friendship Jade and Kai comes before Kai and Luz, so
addEdge adds those first. But since addEdge adds to the front of the list, Kai-Luz ends up being at the front of the list
after they are both added. So when BFS runs, it encounters this friendship first and explores it deeper and discovers Milo
and Nia through Luz.

### 3. BFS or DFS. Why does degrees of separation use BFS and not DFS? Describe a network where DFS would print a longer path.
Degrees of separation uses BFS because it finds the shortest distance between two nodes by searching radially, as in it searches 1
friendship away, then 2, then 3, and so on. DFS searches down one path until it can't go any deeper, so it might not
return the absolute shortest path. An example is if there was a path of A-B-C-D-E and path A-F-E. DFS would explore the
first path all the way, and return that, when the shorter path would never get discovered.

### 4. Big O. With V people and E friendships, what is the Big O of one call to degreesOfSeparation? Your load looks up two names in index_ for every FRIENDS line. With P people and F friendships, what is the Big O of load on average? What would it be if every name landed in the same bucket?
The Big O of degreesOfSeparation is O(V + E) because each vertex V is visited and each edge E is also checked. The
The Big O of load on average is O(P + F) because each person and their friendships take constant time operations when
being hashed and added to the buckets. If every name landed in the same bucket, then it would be O(P^2 + F) because each
insertion would require walking down the list of P people to insert.

### 5. Double pointers. adj_ is a Node\<int>\**. In PA2, choices_ was a Scene\<T>**. What is the same about them, and what is different? Why is adj_ sized to capacity and not to the number of friendships?
These two double pointers are the same because they both act as an array of Node or Scene pointers. The difference is that
each element in the choices array points to an individual scene, whereas each element in the adj array points to a linked
list of integers that act as vertices of people. adj_ is sized to capacity and not the number of friendships because some
people may not have any friends, which may cause a size error in the array. Rather, every person needs their own slot in
the array, even if they have no friends.

### 6. Your network. Describe your network in two or three sentences. Run all three questions on it. What did the program tell you that you did not expect?
My network contains the names of Overwatch characters and some information that describes them. I made some friendships
between the characters and made different sizes of friend groups. For degrees of separation, I ran it on Tracer and Sojourn,
who are 8 degrees apart. Tracer's suggested friends included Mercy, who has 2 mutual friends, and there are 3 friend groups
of 10, 4, and 2 people. I was surprised to see that I made the shortest path from Tracer to Sojourn so long, but I guess
it makes sense when it is a friend group of 10 people.

## Hash Report

Report for sample network:
```
Names: 17
Buckets: 29
Load factor: 0.586207
Bucket 2: ## Dani Ivan
Bucket 5: ## Ben Eli
Bucket 6: # Gus
Bucket 7: # Omar
Bucket 11: # Kai
Bucket 15: ## Hana Priya
Bucket 16: ### Fatima Jade Nia
Bucket 17: ## Ava Milo
Bucket 21: # Luz
Bucket 26: # Cruz
Bucket 27: # Quinn
Longest chain: 3
```

Report for my network:
```
Names: 16
Buckets: 29
Load factor: 0.551724
Bucket 0: ### Winston Cassidy Ashe
Bucket 2: # Hanzo
Bucket 5: # Sojourn
Bucket 10: # Mercy
Bucket 12: # Roadhog
Bucket 13: # Junkrat
Bucket 15: # Echo
Bucket 16: # Genji
Bucket 17: ## Tracer Sombra
Bucket 20: # Reaper
Bucket 22: # Mei
Bucket 28: ## Widowmaker Moira
Longest chain: 3
```

Report for my copy network (right BEFORE rehashing):
```
Names: 29
Buckets: 29
Load factor: 1
Bucket 0: ### Winston Cassidy Ashe
Bucket 2: # Hanzo
Bucket 3: # Test8
Bucket 5: ## Sojourn Test3
Bucket 6: # Test6
Bucket 7: ## Test1 Test4
Bucket 8: # Test11
Bucket 10: # Mercy
Bucket 12: # Roadhog
Bucket 13: # Junkrat
Bucket 15: # Echo
Bucket 16: ### Genji Test2 Test13
Bucket 17: ## Tracer Sombra
Bucket 20: # Reaper
Bucket 22: ### Mei Test5 Test9
Bucket 24: # Test7
Bucket 25: ## Test10 Test12
Bucket 28: ## Widowmaker Moira
Longest chain: 3
```

Report for my copy network (right AFTER rehashing):
```
Names: 30
Buckets: 59
Load factor: 0.508475
Bucket 1: # Test14
Bucket 5: # Test4
Bucket 11: # Test11
Bucket 12: # Cassidy
Bucket 13: # Mercy
Bucket 14: # Genji
Bucket 16: # Roadhog
Bucket 20: # Test2
Bucket 21: # Test10
Bucket 22: # Test5
Bucket 23: ## Sombra Test13
Bucket 27: ## Mei Test8
Bucket 30: # Test7
Bucket 32: # Winston
Bucket 35: # Ashe
Bucket 36: # Reaper
Bucket 40: # Test9
Bucket 44: ### Echo Sojourn Moira
Bucket 45: # Test12
Bucket 46: # Tracer
Bucket 47: # Test3
Bucket 49: # Test1
Bucket 50: ## Hanzo Widowmaker
Bucket 51: # Test6
Bucket 53: # Junkrat
Longest chain: 3
```

It took 30 names for the unordered_map to rehash itself. Rehashing is when the load factor reaches a certain threshold
and the map must increase the number of buckets it has to make more room and rehash all
the keys. As we can see, the load factor right before rehashing was 1, which means there were 29 names and 29 buckets, and the load
factor right after was roughly .5, which is half the size. We can also see that the number of buckets roughly doubled.