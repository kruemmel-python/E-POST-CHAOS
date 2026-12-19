#pragma once
// The four machine-local preferences are separate from the four player profiles.
// Recover only from a completed, verified copy. Keep the damaged original for diagnosis.
namespace preferencesBackup {
namespace fs=std::filesystem;
bool fingerprint(const fs::path& path,unsigned& digest){
    std::error_code ec;
    if(!fs::is_regular_file(path,ec)||fs::file_size(path,ec)>32768||ec||
       (GetFileAttributesW(path.c_str())&FILE_ATTRIBUTE_REPARSE_POINT))return false;
    std::ifstream in(path,std::ios::binary);
    char c;digest=2166136261u;
    while(in.get(c))digest=(digest^static_cast<unsigned char>(c))*16777619u;
    return in.eof();
}
void remember(const fs::path& path){
    unsigned hash=0,saved=0;if(!fingerprint(path,hash))return;
    auto backup=path;backup+=".stand";
    auto tmp=backup;tmp+=".neu";
    if(!CopyFileW(path.c_str(),tmp.c_str(),TRUE))return;
    if(!fingerprint(tmp,saved)||hash!=saved||!MoveFileExW(tmp.c_str(),backup.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
        DeleteFileW(tmp.c_str());return;
    }
    auto meta=backup;meta+=".check";auto temp=meta;temp+=".tmp";
    if(GetFileAttributesW(temp.c_str())!=INVALID_FILE_ATTRIBUTES)return;
    std::ofstream out(temp);out<<hash;out.close();
    if(!out||!MoveFileExW(temp.c_str(),meta.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))DeleteFileW(temp.c_str());
}
bool recover(const fs::path& path){
    unsigned hash=0,saved=0;auto backup=path;backup+=".stand";
    auto meta=backup;meta+=".check";std::ifstream in(meta);
    if(!(in>>hash)||!fingerprint(backup,saved)||hash!=saved)return false;
    std::error_code ec;
    if(fs::exists(path,ec)){
        unsigned before=0;
        if(!fingerprint(path,before)||before==hash)return false;
        auto prior=path;prior+=L".beschädigt."+std::to_wstring(GetTickCount64());
        if(!CopyFileW(path.c_str(),prior.c_str(),TRUE))return false;
    }
    auto tmp=path;tmp+=".wiederherstellen";
    if(!CopyFileW(backup.c_str(),tmp.c_str(),TRUE))return false;
    if(MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return true;
    DeleteFileW(tmp.c_str());return false;
}
}
