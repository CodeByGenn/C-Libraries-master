
namespace lasd {

    template <typename Data>
    bool DictionaryContainer<Data>::InsertAll(const TraversableContainer<Data> & tc) {

    bool flag = true;
    tc.Traverse([this, &flag](const Data & data){
        flag &= this->Insert(data);
    });
    return flag;
};

template <typename Data>
bool DictionaryContainer<Data>::RemoveAll(TraversableContainer<Data>& tc) {

    bool flag = true;
    tc.Traverse([this, &flag](const Data & data){
        flag &= this->Remove(data);
    });
    return flag;
}

template <typename Data>
bool DictionaryContainer<Data>::InsertSome(const TraversableContainer<Data>& tc) {

    bool x = false;
    bool flag = true;
    tc.Traverse([this, &flag, &x](const Data & data){
        flag = this->Insert(data);
        if(flag == true){
            x = true;
        }
            
    });
    return x;
}

template <typename Data>
bool DictionaryContainer<Data>::RemoveSome(TraversableContainer<Data>& tc) {
    bool flag = true;
    bool x = false;
    tc.Traverse([this, &flag, &x](const Data & data){
        flag = this->Remove(data);

        if(flag == true){
            x = true;
        }
    }
    );
    return x;
}


template <typename Data>
bool DictionaryContainer<Data>::InsertAll(MappableContainer<Data> && mbc) {
    bool flag = true;

    mbc.Traverse([this, &flag](const Data & data) {
        flag &= this->Insert(std::move(data));
    });
    return flag;
}



template <typename Data>
bool DictionaryContainer<Data>::InsertSome(MappableContainer<Data>&& mb) {
    bool x = false;
    bool flag = true;

    mb.Traverse([this, &flag, &x](const Data & data){
        flag = this->Insert(std::move(data));
        if(flag == true){
            x = true;
        }
    });
    return x;
}
}