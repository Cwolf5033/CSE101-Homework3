// CSE 101 Programming Assignment: Six Degrees of Kevin Bacon
// Name: Rylan Booth
// CruzID: rdbooth
//
// Implement every function declared in graph.h. You may add your own helper
// functions, but mark them static. Do not use std::queue, std::deque, or
// std::priority_queue: use your own Queue from queue.h.
#include "graph.h"
#include "queue.h"
#include <sstream>
#include <iostream>




// ---------------------------------------------------------------------------
// Part 2: building the graph (Section 4)
// ---------------------------------------------------------------------------

int addActor(Graph& g, const std::string& name) {
    auto exists = g.actorId.find(name);
    if(exists != g.actorId.end())
    {
        return exists->second;
    }

    g.actorName.push_back(name);
    g.actorId[name] = g.actorName.size() - 1;
    g.adj.push_back({});

    return g.actorId[name];
}

int findActor(const Graph& g, const std::string& name) {
    auto exists = g.actorId.find(name);
    if(exists != g.actorId.end())
    {
        return exists->second;
    }
    return -1;
}

void addMovie(Graph& g, const std::string& title, const std::vector<int>& cast) {
    g.movieTitle.push_back(title);
    if(cast.size() == 1) return;
    for(size_t i = 0; i < cast.size(); i++)
    {
        for(size_t j = i + 1; j < cast.size(); j++)
        {
            if(cast[i] != cast[j])
            {
                Edge temp;
                temp.actor = cast[j];
                temp.movie = g.movieTitle.size() - 1;
                g.adj[cast[i]].push_back(temp);

                temp.actor = cast[i];
                g.adj[cast[j]].push_back(temp);
            }
        }
    }
}

int costars(const Graph& g, int actor) {
    std::unordered_map<int,int> actors;
    //for every edge of actor
    //  check if edge.actor already found
    //  if so, skip
    //  else count++, add actor to list


    for (const auto& edge : g.adj[actor]) {
        actors[edge.actor]++;
    }

    return actors.size();
}

int common(const Graph& g, int a, int b) {
    std::unordered_map<int, int> seen;
    if(a == b) return costars(g, a);

    
    for (const auto& edgeA : g.adj[a]) {
        if (edgeA.actor != a && edgeA.actor != b) {
            seen[edgeA.actor] = 1;
        }
    }

    
    int count = 0;
    for (const auto& edgeB : g.adj[b]) {
        auto it = seen.find(edgeB.actor);
        if (it != seen.end() && it->second == 1) {
            count++;
            it->second = 2; 
        }
    }

    return count;
}

// ---------------------------------------------------------------------------
// Part 3: shortest paths (Section 5)
// ---------------------------------------------------------------------------

void bfs(const Graph& g, int source, int blocked, int maxDist,
         std::vector<int>& dist, std::vector<Edge>& parent) {
        
    dist.assign(g.actorId.size(), -1);
    parent.assign(g.actorId.size(), Edge{-1,-1});
    if(source == blocked || (maxDist < 0 && maxDist != -1))
    {
        return;
    }

    Queue q;
    dist[source] = 0;
    enqueue(q, source);

    while(!isEmpty(q))
    {
        int curr = dequeue(q);
        if(dist[curr] == maxDist) continue;
        for(const Edge& neighbor : g.adj[curr])
        {
            int v = neighbor.actor;
            if(v != blocked && dist[v] == -1)
            {
                dist[v] = dist[curr] + 1;
                parent[v] = Edge{curr, neighbor.movie};
                enqueue(q, v);
            }
        }
    }

}

std::string formatPath(const Graph& g, int source, int target,
                       const std::vector<Edge>& parent) {
    if(source == target) return g.actorName[source];
    std::vector<Edge> path;
    for (int curr = target; curr != source; curr = parent[curr].actor)
    {
        path.push_back(Edge{curr, parent[curr].movie});
    }
    

    std::ostringstream oss;
    oss << g.actorName[source];
    for (int i = static_cast<int>(path.size()) - 1; i >= 0; --i) {
        oss << " -(" << g.movieTitle[path[i].movie] << ")- " << g.actorName[path[i].actor];
    }
    //std::cout << std::endl << oss.str() << std::endl;
    std::string temp = oss.str();
    return temp;
}

// ---------------------------------------------------------------------------
// Part 4: one BFS, different questions (Section 6)
// ---------------------------------------------------------------------------

int within(const Graph& g, int actor, int k) {
    std::vector<bool> visited(g.actorName.size(), false);
    std::vector<int> dist(g.actorName.size(), -1);

    Queue q;
    visited[actor] = true;
    dist[actor] = 0;
    enqueue(q,actor);
    int count = 0;
    while(!isEmpty(q))
    {
        int curr = dequeue(q);
        if(curr != actor) count++;
        

        if(dist[curr] < k)
        {
            for(const Edge& edge : g.adj[curr])
            {
                if(!visited[edge.actor])
                {
                    dist[edge.actor] = dist[curr] + 1;
                    visited[edge.actor] = true;
                    enqueue(q,edge.actor);
                }
            }
        }
    }
    //std::cout << std::endl << count << std::endl;
    return count;
}

int farthest(const Graph& g, int actor) {
    std::vector<bool> visited(g.actorName.size(), false);
    std::vector<int> dist(g.actorName.size(), -1);

    Queue q;
    visited[actor] = true;
    dist[actor] = 0;
    enqueue(q,actor);
    
    while(!isEmpty(q))
    {
        int curr = dequeue(q);
        

        for(const Edge& edge : g.adj[curr])
        {
            if(!visited[edge.actor])
            {
                dist[edge.actor] = dist[curr] + 1;
                visited[edge.actor] = true;
                enqueue(q,edge.actor);
            }
        }
        
    }
    //std::cout << std::endl << count << std::endl;
    int largest = -1;
    for(size_t i = 0; i < dist.size(); i++)
    {
        if(dist[i] > largest)
        {
            largest = dist[i];
        }
    }
    return largest;
}

int avoid(const Graph& g, int a, int b, int blocked) {
    if(blocked == a || blocked == b) return -1;
    if(a == b) return 0;

    std::vector<int> dist(g.actorName.size(), -1);
    Queue q;
    std::vector<bool> visited(g.actorName.size(), false);
    if(blocked >= 0 && blocked < (int)visited.size()) visited[blocked] = true;
    

    visited[a] = true;
    dist[a] = 0;
    enqueue(q, a);

    while(!isEmpty(q))
    {
        int curr = dequeue(q);

        if(curr == b) return dist[curr];

        for(const Edge& edge : g.adj[curr])
        {
            if(!visited[edge.actor])
            {
                visited[edge.actor] = true;
                dist[edge.actor] = dist[curr] + 1;
                enqueue(q, edge.actor);
            }
        }
    }
    return -1;

    
}

// ---------------------------------------------------------------------------
// Part 5: new BFS techniques (Section 7)
// ---------------------------------------------------------------------------

int countShortestPaths(const Graph& g, int a, int b) {
    if(a == b) return 1;
    std::vector<int> dist(g.actorName.size(), INT32_MAX);
    std::vector<long long> ways(g.actorName.size(), 0);
    std::vector<int> lastSeenFrom(g.actorName.size(), -1);
    Queue q;
    dist[a] = 0;
    ways[a] = 1;
    enqueue(q, a);
    while(!isEmpty(q))
    {
        int curr = dequeue(q);
        if(dist[curr] >= dist[b]) continue;
        for(const Edge& edge: g.adj[curr])
        {
            if(lastSeenFrom[edge.actor] == curr) continue;
            lastSeenFrom[edge.actor] = curr;
            
            if(dist[edge.actor] > dist[curr] + 1)
            {
                dist[edge.actor] = dist[curr] + 1;
                ways[edge.actor] = ways[curr];
                enqueue(q, edge.actor);
            }
            else if(dist[edge.actor] == dist[curr] + 1)
            {
                ways[edge.actor] = (ways[edge.actor] + ways[curr]) % 1000000007;
            }
        }
    }
    return ways[b];
}

static std::vector<int> getDistances(const Graph& g, int a)
{
    std::vector<int> dist(g.actorName.size(), -1);
    Queue q;

    dist[a] = 0;
    enqueue(q, a);
    while(!isEmpty(q))
    {
        int curr = dequeue(q);
        for(const Edge& edge: g.adj[curr])
        {
            if(dist[edge.actor] == -1)
            {
                dist[edge.actor] = dist[curr] + 1;
                enqueue(q, edge.actor);
            }
        }
    }
    return dist;
}
int meet(const Graph& g, int a, int b) {
    std::vector<int> distA = getDistances(g, a);
    if(distA[b] == -1) return 0;

    std::vector<int> distB = getDistances(g, b);

    int count = 0;
    int shortestDist = distA[b];

    for(size_t m = 0; m < g.actorName.size(); ++m)
    {
        if(distA[m] != -1 && distB[m] != -1)
        {
            if(distA[m] + distB[m] == shortestDist) count++;
        }
    }
    return count;
}

