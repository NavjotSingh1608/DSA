class SGT{
    public:
    vector<int> seg;

    SGT(int n){
        seg.resize(4*n + 1);
    }

    void build(int ind, int low, int high, vector<int> tree){

        if(low == high){
            seg[ind] = tree[low];
            return ;
        }

        int mid = (low + high)/2;
        build(2*ind+1,low,mid,tree);
        build(2*ind+1,mid+1,high,tree);

        seg[ind] = min(seg[2*ind+1],seg[2*ind+2]);
    }

    int query(int ind, int low, int high, int l, int r){
        // completly overlap
        if(low >= l && high >= r){
            return seg[ind];
        }
        // no overlap
        if(l > high && r < low) return INT_MAX;

        // partial
        int mid = (low + high)/2;
        int left = query(2*ind + 1,low,mid+1,l,r);
        int right = query(2*ind + 2,mid+1,high,l,r);

        return min(left,right);
    }

    void update(int ind, int low, int high, int i, int val){
        if(low == high){
            seg[ind] = val;
            return;
        }

        int mid = (low + high)/2;
        if(i<=mid) update(2*ind + 1,low,mid+1,i,val);
        else update(2*ind + 2,mid+1,high,i,val);

        seg[ind] = min(seg[2*ind + 1], seg[2*ind + 2]);
    }
};