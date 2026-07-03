namespace lasd {
    
    template <typename Data, typename Accumulator>
    using FoldFun = typename TraversableContainer<Data>::template FoldFun<Accumulator>;
    
    template <typename Data>
    bool TraversableContainer<Data>::Exists(const Data & data) const noexcept {
        bool flag = false;
        Traverse([data, &flag](const Data &cd) { flag |= (cd == data);});
        return flag;
    };


    template<typename Data>
    using TraverseFun = TraversableContainer<Data>::TraverseFun;
    template <typename Data>
    void PreOrderTraversableContainer<Data>::Traverse(TraverseFun func) const {
        PreOrderTraverse(func);
    }

    
    template <typename Data>
    template <typename Accumulator>
    Accumulator TraversableContainer<Data>::Fold(FoldFun<Accumulator> ff, Accumulator acc) const {
        Accumulator temp = acc;
        Traverse([&temp, ff](const Data & data) { temp = ff(data, temp); });
        return temp;
    
    };
    

    template <typename Data>
    void PostOrderTraversableContainer<Data>::Traverse(TraverseFun tf) const {
        PostOrderTraverse(tf);
    }
    

    template <typename Data>
    template <typename Accumulator>
    Accumulator PostOrderTraversableContainer<Data>::PostOrderFold(FoldFun<Accumulator> ff, Accumulator acc) const {
        Accumulator temp = acc;
        PostOrderTraverse([&temp, ff](const Data & data) { temp = ff(data, temp);});
        return temp;
    }


    template <typename Data>
    template <typename Accumulator>
    Accumulator PreOrderTraversableContainer<Data>::PreOrderFold(FoldFun<Accumulator> ff, Accumulator acc) const {

        Accumulator temp = acc;
        PreOrderTraverse([&temp, ff](const Data & data) { temp = ff(data, temp);});
        return temp;
    }
    }


