// PC-91368. Compile with C++20. No input files or external libraries.
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <utility>
#include <vector>
using namespace std;
using Mask = uint32_t;
using Family = vector<Mask>;
using Graph = array<Mask,32>;
constexpr Mask bit(int i) {return Mask(1)<<i;}
constexpr int first(Mask x) {return countr_zero(x);}
constexpr int size_of(Mask x) {return popcount(x);}
constexpr int nmax=22,degree=9;

// Close an under-approximation of orthogonality using support in each basis.
// An outside ray with just two possible coordinates must use both.
bool force(const Family& f,int n,Graph& g) {
    // All rays distinct. Edges store orthogonality, without loops.
    for (;;) {
        bool change=false;
        for(int i=0;i<n;++i) if((g[i]&bit(i)) || size_of(g[i])>degree)return false;
        for(Mask b:f) {
            for(int i=0;i<n;++i) if(!(b&bit(i))) {
                Mask c=b&~g[i];
                if(size_of(c)<2) return false;
                for(int j=0;j<n;++j) if(i!=j) {
                    Mask both=c&~g[j];
                    if(!both && !(g[i]&bit(j))) {
                        g[i]|=bit(j);g[j]|=bit(i);
                        change=true;
                    } else if(size_of(c)==2 && size_of(both)==1 && (g[i]&bit(j))) {
                        g[j]|=both;g[first(both)]|=bit(j);
                        change=true;
                    }
                }
            }
        }
        if(!change)return true;
    }
}
// Encode the incidence matrix by splitting each current column class in two.
// At each stage prefer a row with largest counts in the ordered classes.
string key(const Family& rows,const Family& parts) {
    if(rows.empty())return "";
    string best,tail;
    Family ties;
    for(Mask b:rows) {
        string prefix;
        for(Mask group:parts)prefix+=char('0'+size_of(b&group));
        if(prefix<best)continue;
        if(prefix>best){best=prefix;ties.clear();}
        ties.push_back(b);
    }
    for(Mask b:ties) {
        Family left,sub;
        for(Mask d:rows)if(d!=b)left.push_back(d);
        for(Mask group:parts) {
            if(group&b)sub.push_back(group&b);
            if(group&~b)sub.push_back(group&~b);
        }
        tail=max(tail,key(left,sub));
    }
    return best+"."+tail;
}

// A level contains one labelled example for each incidence type found.
// Recursively specify how many rays the new basis takes from each class.
// All missing rays of the new basis are fresh labels.
using Level=map<string,Family>;
struct Build {
    const Family& rows;
    int n;
    Graph g;
    Level& out;
    Family groups;
    void add(int p,Mask chosen,int count) {
        if(count==5 || p==int(groups.size())) {
            int m=n+5-count;
            if(m>nmax)return;
            Mask b=chosen|(bit(m)-bit(n));
            Family f=rows; f.push_back(b);
            Graph a=g;
            for(Mask x=b;x;x&=x-1)a[first(x)]|=b^bit(first(x));
            if(!force(f,m,a))return;
            out.emplace(key(f,{bit(nmax)-1}),f);
            return;
        }
        add(p+1,chosen,count);
        for(Mask x=groups[p];x;x&=x-1) {
            int i=first(x);
            chosen|=bit(i);++count;
            // A fourth shared ray forces identical bases. Neither bound
            // below can be repaired by adding more rays to chosen.
            for(Mask b:rows)if(size_of(chosen&b)>3)return;
            for(Mask y=chosen;y;y&=y-1)if(size_of(g[first(y)]|chosen)>degree+1)return;
            add(p+1,chosen,count);
            if(count==5)return;
        }
    }
    void run() {
        groups={bit(n)-1};
        for(Mask b:rows){
            Family sub;
            for(Mask group:groups) {
                if(group&b)sub.push_back(group&b);
                if(group&~b)sub.push_back(group&~b);
            }
            groups=std::move(sub);
        }
        add(0,0,0);
    }
};
int order(const Family& rows) {
    return bit_width(*max_element(rows.begin(),rows.end()));
}
Graph base_graph(const Family& rows,int n) {
    Graph g{};
    for(Mask b:rows)for(Mask x=b;x;x&=x-1)g[first(x)]|=b^bit(first(x));
    if(!force(rows,n,g))abort();
    return g;
}

// Each mask below is a sufficient certificate *if* all pairs within
// the mask are nonorthogonal. We need not find every certificate.
struct Verify {
    const Family& f;
    int n;
    Family paths;
    uint64_t nodes=0;
    Graph incidence{};

    void plans(int start, Mask chosen, Mask covered, const Graph& g) {
        int p = size_of(chosen);
        int left = int(f.size()) - size_of(covered);
        if (!left || (p==1 && left<=3) || (p==2 && left==1)) {
            paths.push_back(chosen);
            return;
        }
        for (int i=start; i<n; ++i) {
            if (!(incidence[i]&covered) && !(g[i]&chosen))
                plans(i+1, chosen|bit(i), covered|incidence[i], g);
        }
    }

    // Test a necessary condition for rays in s to span at most a plane.
    // Every two distinct rays there would span that plane. A ray which
    // is orthogonal to two must then be orthogonal to the entire set.
    bool needs_three(Mask s, const Graph& g) const {
        for (int i=0; i<n; ++i) {
            if (size_of(g[i]&s)<2) continue;
            if ((s&bit(i)) || size_of(g[i]|s)>degree) return true;
        }
        return false;
    }

    // The span of a triple and that of all its common neighbours are
    // perpendicular. They cannot both require at least three dimensions.
    bool impossible(const Graph& g) const {
        for (int i=0; i<n; ++i) for (int j=0; j<i; ++j) {
            Mask pair=g[i]&g[j];
            if (size_of(pair)<3) continue;
            for (int k=0; k<j; ++k) {
                Mask common=pair&g[k];
                if (size_of(common)>=3 && needs_three(bit(i)|bit(j)|bit(k),g)
                                      && needs_three(common,g)) return true;
            }
        }
        return false;
    }

    // True means that no uncolourable realisation extends these decisions.
    // Marker bits in banned stand for nonorthogonality.
    bool check(Graph g, Graph banned) {
        if (nodes==numeric_limits<uint64_t>::max()) abort();
        ++nodes;
        if (!force(f,n,g)) return true;
        Mask available=0;
        for (int i=0; i<n; ++i) {
            if (g[i]&banned[i]) return true;
            if (size_of(g[i])<degree) available|=bit(i);
        }
        using Edges = vector<pair<int,int>>;
        Edges best, options;
        for (Mask w : paths) {
            Mask conflicts=0;
            for (Mask a=w; a; a&=a-1) conflicts |= g[first(a)];
            if (conflicts&w) continue;

            // Every counterexample must spoil w with a still possible edge.
            options.clear();
            for (Mask a=w&available; a; a&=a-1) {
                int i=first(a);
                Mask earlier=w & available & ~banned[i] & (bit(i)-1);
                for (Mask b=earlier; b; b&=b-1)
                    options.emplace_back(i, first(b));
            }
            if (options.empty()) return true;
            if (best.empty() || options.size()<best.size()) {
                best=options;
                if (best.size()==1) break;
            }
        }
        if (best.empty()) return impossible(g);
        // Split on the first new orthogonality of this witness.
        for (auto [i,j] : best) {
            Graph next=g;
            next[i]|=bit(j);
            next[j]|=bit(i);
            if (!check(next,banned)) return false;
            banned[i]|=bit(j);
            banned[j]|=bit(i);
        }
        return true;
    }

    bool test(const Graph& g) {
        for (int i=0; i<int(f.size()); ++i)
            for (Mask x=f[i]; x; x&=x-1)
                incidence[first(x)] |= bit(i);
        plans(0,0,0,g);
        return check(g,{});
    }
};

int main() {
    Level now={{"first",{31}}};
    for (int k=1; !now.empty(); ++k) {
        Level next;
        uint64_t count=0, worst=0;
        for (const auto& item : now) {
            const Family& f=item.second;
            int n=order(f);
            if (f.size()>=32 || f.size()!=size_t(k)) abort();
            Graph g=base_graph(f,n);
            Verify v{f,n,{}};
            if (!v.test(g)) {
                cerr<<"Unresolved family";
                for (Mask b : f) cerr<<" "<<b;
                cerr<<endl;
                return 1;
            }
            if (count>numeric_limits<uint64_t>::max()-v.nodes) abort();
            count+=v.nodes;
            worst=max(worst,v.nodes);
            // Even a colourable family may have uncolourable extensions.
            Build{f,n,g,next,{}}.run();
        }
        cout<<k<<" bases, "<<now.size()<<" families, "<<count
            <<" nodes, max "<<worst<<endl;
        now=std::move(next);
    }
    cout<<"No extensions remain."<<endl;
}
