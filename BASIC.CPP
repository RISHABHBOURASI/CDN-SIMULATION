#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Content {
    string id;
    string data;
};

struct EdgeServer {
    string region;
    unordered_map<string, Content> cache; // contentId -> Content
};

class CDN {
    vector<EdgeServer> edges;
    unordered_map<string, Content> origin;
public:
    CDN() {
        edges.push_back({"Asia", {}});
        edges.push_back({"Europe", {}});
        edges.push_back({"America", {}});
    }

    void addContentToOrigin(string id, string data) {
        origin[id] = {id, data};
    }

    string getContent(string contentId, string userRegion) {
        for (auto &edge : edges) {
            if (edge.region == userRegion) {
                if (edge.cache.find(contentId) != edge.cache.end()) {
                    return "[Cache HIT from " + edge.region + "] " + edge.cache[contentId].data;
                } else {
                    edge.cache[contentId] = origin[contentId];
                    return "[Cache MISS → fetched from Origin, cached at " + edge.region + "] " + origin[contentId].data;
                }
            }
        }
        return "Region not found!";
    }
};

int main() {
    srand(time(0));
    CDN cdn;
    cdn.addContentToOrigin("1", "Homepage HTML");
    cdn.addContentToOrigin("2", "Logo Image");
    cdn.addContentToOrigin("3", "Video.mp4");

    cout << cdn.getContent("1", "Asia") << endl;
    cout << cdn.getContent("1", "Asia") << endl; // cache hit
    cout << cdn.getContent("2", "Europe") << endl;
    cout << cdn.getContent("3", "America") << endl;
}
