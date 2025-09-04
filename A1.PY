import random
import time

class CDN:
    def __init__(self):
        self.origin = {
            "1": "Homepage HTML",
            "2": "Logo Image",
            "3": "Video.mp4"
        }
        self.edge_servers = {
            "Asia": {},
            "Europe": {},
            "America": {}
        }
        self.latency = {"Asia": 50, "Europe": 100, "America": 150}  # ms

    def get_content(self, content_id, region):
        if content_id in self.edge_servers[region]:
            print(f"[Cache HIT at {region}]")
            time.sleep(self.latency[region]/1000)
            return self.edge_servers[region][content_id]
        else:
            print(f"[Cache MISS at {region}] Fetching from origin...")
            time.sleep(0.2)  # origin fetch delay
            content = self.origin[content_id]
            self.edge_servers[region][content_id] = content
            return content

cdn = CDN()
print(cdn.get_content("1", "Asia"))
print(cdn.get_content("1", "Asia"))
print(cdn.get_content("2", "Europe"))
print(cdn.get_content("3", "America"))
