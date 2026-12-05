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
    for (const auto& actorName : g.actorName) {
        if(name == actorName)
        {
            return g.actorId[name];
        }
    }

    g.actorName.push_back(name);
    g.actorId[name] = g.actorName.size() - 1;
    g.adj.push_back({});

    return g.actorId[name];
}

int findActor(const Graph& g, const std::string& name) {
    if(g.actorId.find(name) != g.actorId.end())
    {
        return g.actorId.find(name)->second;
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
    int count = 0;
    for (const auto& edgeA : g.adj[a]) {
        for(const auto& edgeB : g.adj[edgeA.actor])
        {
            if(edgeB.actor == b)
            {
                count++;
            }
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
    return oss.str();
}

// ---------------------------------------------------------------------------
// Part 4: one BFS, different questions (Section 6)
// ---------------------------------------------------------------------------

int within(const Graph& g, int actor, int k) {
    (void)g; (void)actor; (void)k;  // TODO
    return 0;
}

int farthest(const Graph& g, int actor) {
    (void)g; (void)actor;  // TODO
    return 0;
}

int avoid(const Graph& g, int a, int b, int blocked) {
    (void)g; (void)a; (void)b; (void)blocked;  // TODO
    return 0;
}

// ---------------------------------------------------------------------------
// Part 5: new BFS techniques (Section 7)
// ---------------------------------------------------------------------------

int countShortestPaths(const Graph& g, int a, int b) {
    (void)g; (void)a; (void)b;  // TODO
    return 0;
}

int meet(const Graph& g, int a, int b) {
    (void)g; (void)a; (void)b;  // TODO
    return 0;
}
