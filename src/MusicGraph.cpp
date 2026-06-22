#include "MusicGraph.h"

// =============================================================================
// PRIVATE HELPER METHODS
// =============================================================================

int MusicGraph::getSongIndex(const string& id) const {
    for (size_t i=0;i<songsList.size();++i) {
        if (songsList[i].id==id) return i;
    }
    return -1;
}

bool MusicGraph::isVisited(const string& id, const vector<string>& visitedList) const {
    for (size_t i=0;i<visitedList.size();++i) {
        if (visitedList[i]==id) return true;
    }
    return false;
}

// =============================================================================
// PUBLIC METHODS
// =============================================================================

void MusicGraph::addSong(const string& id, const string& title, const string& artist, const string& genre) {
    if (getSongIndex(id)==-1) {
        Song baimoi={id, title, artist, genre}; SongEntry vao={id, baimoi};
        songsList.push_back(vao);
        this->addVertex(id);
    }
}

void MusicGraph::printSongInfo(const string& id) const {
    int kitu=getSongIndex(id);
    if (kitu!=-1) {
        const Song& song=songsList[kitu].data;
        cout<<"["<<song.id<<"] "<<song.title<<" - "<<song.artist;
    }
}

// =============================================================================
// REQUIREMENT 1: Recommend related songs (BFS)
// =============================================================================
void MusicGraph::recommendRelatedSongs(const string& startId) const {
    if (!this->hasVertex(startId)) return;
    cout<<"\n[1] SUGGEST RELATED SONGS FOR: "; printSongInfo(startId);
    cout<<"\n-------------------------------------------------\n";
    vector<string> datham;
    vector<string> hamdoi;
    size_t head=0;
    datham.push_back(startId);
    hamdoi.push_back(startId);
    while (head<hamdoi.size()) {
        string cuVe=hamdoi[head++];
        vector<Edge> hangxom=this->getNeighbors(cuVe);
        for (size_t i=0;i<hangxom.size();++i) {
            string neVe=hangxom[i].target;
            if (!isVisited(neVe, datham)) {
                datham.push_back(neVe); hamdoi.push_back(neVe);
                cout<<"-> "; printSongInfo(neVe);
                cout<<"\n";
            }
        }
    }
}

// =============================================================================
// REQUIREMENT 2: Create playlist by clusters (Connected Components using BFS)
// =============================================================================
void MusicGraph::generatePlaylistsByClusters() const {
    cout<< "\n[2] CREATE PLAYLIST BY CLUSTERS (CONNECTED COMPONENTS)\n";
    cout<< "-------------------------------------------------\n";
    int a=this->adjList.size(); if (a==0) return;
    vector<vector<int>> unAdj(a);
    for (int i=0;i<a;++i) {
        for (size_t j=0;j<adjList[i].neighbors.size();++j) {
            int targetIdx=this->getVertexIndex(adjList[i].neighbors[j].target);
            if (targetIdx!= -1) {
                unAdj[i].push_back(targetIdx);
                unAdj[targetIdx].push_back(i); 
            }
        }
    }

    vector<bool> Datham(a, false);
    int playlistCount=1;

    for (int i=0;i<a;++i) {
        if (!Datham[i]) {
            cout<<"=== Playlist "<<playlistCount++<<" ===\n";
            vector<int> Hamdoi;
            size_t head=0;
            Datham[i]=true;
            Hamdoi.push_back(i);
            while (head<Hamdoi.size()) {
    int b=Hamdoi[head++];
    cout<<"  * "; // <--- Thêm 2 dấu cách vào trước dấu *
    printSongInfo(this->adjList[b].vertex);
    cout<<"\n";
    for (size_t k=0;k<unAdj[b].size();++k) {
        int c=unAdj[b][k];
        if (!Datham[c]) {
            Datham[c]=true;
            Hamdoi.push_back(c);
        }
    }
}
        }
    }
}

// =============================================================================
// REQUIREMENT 3: Smooth song transition (Dijkstra's Algorithm)
// =============================================================================
void MusicGraph::findSmoothTransition(const string& startId, const string& endId) const {
    cout<<"\n[3] SMOOTHEST TRANSITION (DIJKSTRA)\n";
    cout<<"From: "; printSongInfo(startId); cout << "\n";
    cout<<"To: "; printSongInfo(endId); cout << "\n";
    cout<<"-------------------------------------------------\n";
    int a=this->adjList.size();
    int kitubatdau=this->getVertexIndex(startId);
    int kituketthuc=this->getVertexIndex(endId);
    if (kitubatdau==-1 || kituketthuc==-1) {
        cout<<"Error: Song not found!\n";
        return;
    }
    vector<double> di(a, 999999999.0);
    vector<int> pr(a, -1);
    vector<bool> datham(a, false);
    di[kitubatdau]=0;
    for (int i=0;i<a;++i) {
        int b=-1;
        double minDi=999999999.0;
        for (int j=0;j<a;++j) {
            if (!datham[j] && di[j]<minDi) {
                minDi=di[j];
                b=j;
            }
        }
        if (b==-1 || b==kituketthuc) break;
        datham[b]=true;
        for (size_t j=0;j<adjList[b].neighbors.size();++j) {
            const Edge& ed=adjList[b].neighbors[j];
            int c=getVertexIndex(ed.target);
            if (c!=-1 && !datham[c] && di[b]+ed.weight<di[c]) {
                di[c]=di[b]+ed.weight;
                pr[c]=b;
            }
        }
    }

    if (di[kituketthuc]==999999999.0) {
        cout<<"No transition path between these two songs.\n";
    } else {
        cout<<"-> Total Deviation (Cost): "<<di[kituketthuc]<<"\n";
        cout<< "-> Playback Order:\n";
        vector<int> pa;
        int cu=kituketthuc;
        while (cu!=-1) {
            pa.push_back(cu);
            cu=pr[cu];
        }
        int s=1;
        for (int i=pa.size()-1;i>= 0;--i) {
            cout<<"   "<<s++<< ". ";
            printSongInfo(adjList[pa[i]].vertex);
            cout << "\n";
        }
    }
}

// =============================================================================
// REQUIREMENT 4: Find the network hub song (In-degree Calculation)
// =============================================================================
void MusicGraph::findMostPopularSong() const {
    int a=adjList.size();
    if (a==0) return;
    cout<<"\n[4] FIND NETWORK HUB SONG (IN-DEGREE)\n";
    cout<<"-------------------------------------------------\n";
    vector<int> ID(a, 0);
    for (int i=0;i<a;++i) {
        for (size_t j=0;j<adjList[i].neighbors.size();++j) {
            int kituchidinh=getVertexIndex(adjList[i].neighbors[j].target);
            if (kituchidinh!=-1) ID[kituchidinh]++;
        }
    }
    int kitulonnhat=0;
    for (int i=1;i<a;++i) {
        if (ID[i]>ID[kitulonnhat]) kitulonnhat=i;
    }
    cout<<"-> Network Hub Song:\n";
    cout<<"   ";
    printSongInfo(adjList[kitulonnhat].vertex);
    cout<<"\n   (In-degree: " <<ID[kitulonnhat]<<")\n";
}

// =============================================================================
// REQUIREMENT 5: Detect music loop (DFS Cycle Detection)
// =============================================================================

bool MusicGraph::dfsCycleHelper(int idx, vector<bool>& visited, vector<bool>& recursionStack,
                                 vector<int>& parent, bool& found) const {
    visited[idx] = true;
    recursionStack[idx] = true;
    for (size_t i=0;i<adjList[idx].neighbors.size();++i) {
        int a=getVertexIndex(adjList[idx].neighbors[i].target);
        if (a==-1) continue;
        if (!visited[a]) {
            parent[a]=idx;
            if (dfsCycleHelper(a, visited, recursionStack, parent, found)) return true;
        } else if (recursionStack[a]) {
            found=true;
            cout<<"-> Music loop detected!\n";
            cout << "-> Loop:\n";
            vector<int> cycle;
            cycle.push_back(a); 
            int cu=idx;
            while (cu!=a && cu!=-1) {
                cycle.push_back(cu);
                cu=parent[cu];
            }
            cycle.push_back(a);
            for (int j=cycle.size()-1;j>=0;--j) {
                cout<< "   ";
                printSongInfo(adjList[cycle[j]].vertex);
                cout<<"\n";
            }
            return true;
        }
    }
    recursionStack[idx] = false;
    return false;
}

void MusicGraph::detectMusicLoop() const {
    cout<<"\n[5] DETECT MUSIC LOOP (DFS CYCLE DETECTION)\n";
    cout<<"-------------------------------------------------\n";
    int a=adjList.size();
    vector<bool> visited(a, false);
    vector<bool> recursionStack(a, false);
    vector<int> parent(a, -1);
    bool found=false;
    for (int i=0;i<a;++i) {
        if (!visited[i]) {
            if (dfsCycleHelper(i, visited, recursionStack, parent, found)) return;
        }
    }
    if (!found) cout << "No music loop detected.\n";
}