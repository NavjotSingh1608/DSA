class DSU{
public:
    vector<int> rank, parent, size;

    DSU(int n){
        rank.resize(n + 1, 0);
        parent.resize(n + 1);
        size.resize(n + 1, 1);
        for(int i = 0; i <= n; i++){
            parent[i] = i;
        }
    }

    int findUPar(int node){
        if(node == parent[node]){
            return node;
        }
        return parent[node] = findUPar(parent[node]);
    }

    void unionbyrank(int u, int v){
        int u_ulp = findUPar(u);
        int v_ulp = findUPar(v);

        if(u_ulp == v_ulp) return;

        if(rank[u_ulp] < rank[v_ulp]){
            parent[u_ulp] = v_ulp;
        } else if(rank[u_ulp] > rank[v_ulp]){
            parent[v_ulp] = u_ulp;
        } else {
            parent[u_ulp] = v_ulp;
            rank[v_ulp]++;
        }
    }
    
    void unionbysize(int u, int v){
        int u_ulp = findUPar(u);
        int v_ulp = findUPar(v);

        if(v_ulp == u_ulp) return;

        if(size[u_ulp] > size[v_ulp]){
            parent[v_ulp] = u_ulp;
            size[u_ulp] += size[v_ulp];
        } else {
            parent[u_ulp] = v_ulp;
            size[v_ulp] += size[u_ulp];
        }
    }
};
