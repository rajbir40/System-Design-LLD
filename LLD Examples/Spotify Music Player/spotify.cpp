#include<bits/stdc++.h>
using namespace std;

class Song{
private:
    string name;
    string artist;
    string audioPath;
public:
    Song(string name,string path,string artist){
        this->name = name;
        this->artist = artist;
        this->audioPath = path;
    }
    string getname(){
        return name;
    }
    string getartist(){
        return artist;
    }
    string getpath(){
        return audioPath;
    }
};

class IAudioOutput{
public:
    virtual void playAudio(Song* song) = 0;
};

class BluetoothSpeakerAPI{
public:
    void playSoundViaBluetooth(){
        cout<<"Playing Song via Bluetooth"<<endl;
    }
};

class WiredSpeakerAPI{
public:
    void playSoundViaWired(){
        cout<<"Playing Song via Wired"<<endl;
    }
};

class HeadphoneSpeakerAPI{
public:
    void playSoundViaHeadphone(){
        cout<<"Playing Song via Headphones"<<endl;
    }
};

class BluetoothAdaptor : public IAudioOutput {
private:
    BluetoothSpeakerAPI* bluetoothDevice;
public:
    BluetoothAdaptor(BluetoothSpeakerAPI* b){
        bluetoothDevice = b;
    }
    void playAudio(Song* song) override {
        bluetoothDevice->playSoundViaBluetooth();
    }
};

class WiredAdaptor : public IAudioOutput {
private:
    WiredSpeakerAPI* wiredDevice;
public:
    WiredAdaptor(WiredSpeakerAPI* w){
        wiredDevice = w;
    }
    void playAudio(Song* song) override {
        wiredDevice->playSoundViaWired();
    }
};

class HeadphoneAdaptor : public IAudioOutput {
private:
    HeadphoneSpeakerAPI* headphoneDevice;
public:
    HeadphoneAdaptor(HeadphoneSpeakerAPI* h){
        headphoneDevice = h;
    }
    void playAudio(Song* song) override {
        headphoneDevice->playSoundViaHeadphone();
    }
};

enum class DeviceType { 
    BLUETOOTH, 
    WIRED,
    HEADPHONES 
};

class DeviceFactory{
public:
    static IAudioOutput* createDevice(DeviceType type){
        if(type==DeviceType::BLUETOOTH){
            return new BluetoothAdaptor(new BluetoothSpeakerAPI);
        }
        else if(type==DeviceType::WIRED){
            return new WiredAdaptor(new WiredSpeakerAPI());
        }
        else if(type==DeviceType::HEADPHONES){
            return new HeadphoneAdaptor(new HeadphoneSpeakerAPI());
        }
        return nullptr;
    }
};

class DeviceManager{
private:
    static DeviceManager* instance;
    IAudioOutput* connectedDevice;
public: 
    static DeviceManager* getInstance(){
        if(instance==nullptr){
            instance = new DeviceManager();
        }
        return instance;
    }
    void connectDevice(DeviceType type){
        // if(connectedDevice){
        //     delete connectedDevice;
        // }
        connectedDevice = DeviceFactory::createDevice(type);

        if(type==DeviceType::BLUETOOTH){
            cout<<"Blutooth Device Connected"<<endl;
        }
        else if(type==DeviceType::WIRED){
            cout<<"Wired Device Connected"<<endl;
        }
        else if(type==DeviceType::HEADPHONES){
            cout<<"Headphone Device Connected"<<endl;
        }
    }
    IAudioOutput* getConnectedDevice(){
        return connectedDevice;
    }
    bool hasOutputDevice(){
        if(!connectedDevice) return false;
        return true;
    }
};

DeviceManager* DeviceManager::instance=nullptr;

class AudioEngine{
private:
    Song* currentSong;
    bool isPlaying;
public:
    AudioEngine(){
        currentSong = nullptr;
        isPlaying = false;
    }
    string getSongTitle(){
        if(currentSong){
            return currentSong->getname();
        }
        return "";
    }
    void playSong(Song* song, IAudioOutput* outputDevice){
        if(isPlaying && currentSong == song) {
            cout<<"Song already playing\n";
            return;
        }
        currentSong = song;
        isPlaying = true;
        cout<<"Playing: "<<song->getname()<<endl;
        outputDevice->playAudio(song);
    }

    void pause() {
        if(!currentSong)
            throw runtime_error("No song playing to pause");
        if(!isPlaying)
            throw runtime_error("Song already paused");
        isPlaying = false;
        cout<<"Paused: "<<currentSong->getname()<<endl;
    }

};

class Playlist {
private:
    string playlistName;
    vector<Song*> songList;
public:
    Playlist(string name) {
        playlistName = name;
    }
    string getPlaylistName() {
        return playlistName;
    }
    const vector<Song*> getSongs() {
        return songList;
    }
    int getSize() {
        return (int)songList.size();
    }
    void addSongToPlaylist(Song* song) {
        if (song == nullptr) {
            throw runtime_error("Cannot add null song to playlist.");
        }
        songList.push_back(song);
    }
};

enum class PlayStrategyType { 
    SEQUENTIAL, 
    RANDOM, 
    CUSTOM_QUEUE 
};

class PlayStrategy{
public:
    virtual void setPlaylist(Playlist* playlist) = 0;
    virtual Song* playNext() = 0;
    virtual Song* playPrevious() = 0;
};

class SequentialStrategy : public PlayStrategy{
private:
    Playlist* playlist;
    int idx;
public:
    SequentialStrategy(){
        playlist = nullptr;
        idx = -1;
    }
    void setPlaylist(Playlist* playlist) override {
        this->playlist = playlist;
        idx = -1;   // reset pointer
    }
    Song* playNext() override{
        idx++;
        cout<<"Playing next song from playlist"<<endl;
        return playlist->getSongs()[idx];
    }
    Song* playPrevious() override {
        idx--;
        return playlist->getSongs()[idx];
    }
};

class StrategyManager {
private:
    static StrategyManager* instance;
    SequentialStrategy* sequentialStrategy;

    StrategyManager() {
        sequentialStrategy = new SequentialStrategy();
    }
public:
    static StrategyManager* getInstance() {
        if (!instance) {
            instance = new StrategyManager();
        }
        return instance;
    }
    PlayStrategy* setStrategy(PlayStrategyType type) {
        if (type == PlayStrategyType::SEQUENTIAL) {
            return sequentialStrategy;
        }
        return sequentialStrategy;
    }
};

StrategyManager* StrategyManager::instance = nullptr;


class PlaylistManager{
private:
    static PlaylistManager* instance;
    map<string,Playlist*> playlists;
public:
    static PlaylistManager* getinstance(){
        if(instance==nullptr){
            instance = new PlaylistManager();
        }
        return instance;
    }
    void createPlaylist(string name){
        Playlist* p = new Playlist(name);
        playlists[name] = p;
    }
    void addSongToPlaylist(string name,Song* song){
        playlists[name]->addSongToPlaylist(song);
    }
    Playlist* getPlaylist(string name){
        return playlists[name];
    }
};

PlaylistManager* PlaylistManager::instance=nullptr;

class MusicPlayerFacade{
private:
    static MusicPlayerFacade* instance;
    PlaylistManager* playlistManager;
    PlayStrategy* playStrategy;
    AudioEngine* audioEngine;
    Playlist* currentPlaylist;
    MusicPlayerFacade(){
        audioEngine = new AudioEngine();
        playlistManager = PlaylistManager::getinstance();
        playStrategy = nullptr;
        currentPlaylist = nullptr;
    }
public:
    static MusicPlayerFacade* getinstance(){
        if(instance==nullptr){
            instance = new MusicPlayerFacade();
        }
        return instance;
    }
    void connectDevice(DeviceType type){
        DeviceManager::getInstance()->connectDevice(type);
    }
    void setPlayStrategy(PlayStrategyType strategy){
        playStrategy = StrategyManager::getInstance()->setStrategy(strategy);
    }
    void loadPlaylist(string name){
        currentPlaylist = playlistManager->getPlaylist(name);
        if(playStrategy)
            playStrategy->setPlaylist(currentPlaylist);
    }
    void playSong(Song* song){
        if(!DeviceManager::getInstance()->hasOutputDevice()){
            throw runtime_error("No audio device connected.");
        }
        IAudioOutput* device = DeviceManager::getInstance()->getConnectedDevice();
        audioEngine->playSong(song,device);
    }
    void pauseSong(Song* song) {
        if (audioEngine->getSongTitle() != song->getname()) {
            throw runtime_error("Cannot pause \"" + song->getname() + "\"; not currently playing.");
        }
        audioEngine->pause();
    }
};

MusicPlayerFacade* MusicPlayerFacade::instance=nullptr;

class MusicPlayerApplication {
private:
    static MusicPlayerApplication* instance;
    vector<Song*> songLibrary;
    MusicPlayerApplication() {}

public:
    static MusicPlayerApplication* getInstance() {
        if (!instance) {
            instance = new MusicPlayerApplication();
        }
        return instance;
    }

    void createSongInLibrary(const string& title, const string& artist,
                                const string& path) {
        Song* newSong = new Song(title, artist, path);
        songLibrary.push_back(newSong);
    }

    Song* findSongByTitle(const string& title) {
        for (Song* s : songLibrary) {
            if (s->getname() == title) {
                return s;
            }
        }
        return nullptr;
    }
    void createPlaylist(const string& playlistName) {
        PlaylistManager::getinstance()->createPlaylist(playlistName);
    }

    void addSongToPlaylist(const string& playlistName,
                            const string& songTitle) {
        Song* song = findSongByTitle(songTitle);
        if (!song) {
            throw runtime_error("Song \"" + songTitle + "\" not found in library.");
        }
        PlaylistManager::getinstance()
            ->addSongToPlaylist(playlistName, song);
    }

    void connectAudioDevice(DeviceType deviceType) {
        MusicPlayerFacade::getinstance()->connectDevice(deviceType);
    }

    void selectPlayStrategy(PlayStrategyType strategyType) {
        MusicPlayerFacade::getinstance()->setPlayStrategy(strategyType);
    }

    void loadPlaylist(const string& playlistName) {
        MusicPlayerFacade::getinstance()->loadPlaylist(playlistName);
    }

    void playSingleSong(const string& songTitle) {
        Song* song = findSongByTitle(songTitle);
        if (!song) {
            throw runtime_error("Song \"" + songTitle + "\" not found.");
        }
        MusicPlayerFacade::getinstance()->playSong(song);
    }

    void pauseCurrentSong(const string& songTitle) {
        Song* song = findSongByTitle(songTitle);
        if (!song) {
            throw runtime_error("Song \"" + songTitle + "\" not found.");
        }
        MusicPlayerFacade::getinstance()->pauseSong(song);
    }

};

MusicPlayerApplication* MusicPlayerApplication::instance = nullptr;

int main() {
    try {
        auto application = MusicPlayerApplication::getInstance();

        // Populate library
        application->createSongInLibrary("Kesariya",  "Arijit Singh",  "/music/kesariya.mp3");
        application->createSongInLibrary("Chaiyya Chaiyya",   "Sukhwinder Singh",  "/music/chaiyya_chaiyya.mp3");
        application->createSongInLibrary("Tum Hi Ho",  "Arijit Singh",  "/music/tum_hi_ho.mp3");
        application->createSongInLibrary("Jai Ho",  "A. R. Rahman",  "/music/jai_ho.mp3");
        application->createSongInLibrary("Zinda",  "Siddharth Mahadevan",  "/music/zinda.mp3");

        // Create playlist and add songs
        application->createPlaylist("Bollywood Vibes");
        application->addSongToPlaylist("Bollywood Vibes", "Kesariya");
        application->addSongToPlaylist("Bollywood Vibes", "Chaiyya Chaiyya");
        application->addSongToPlaylist("Bollywood Vibes", "Tum Hi Ho");
        application->addSongToPlaylist("Bollywood Vibes", "Jai Ho");

        // Connect device
        application->connectAudioDevice(DeviceType::BLUETOOTH);

        //Play/pause a single song
        application->playSingleSong("Zinda");
        application->pauseCurrentSong("Zinda");
        application->playSingleSong("Zinda");  // resume

        cout << "\n-- Sequential Playback --\n";
        application->selectPlayStrategy(PlayStrategyType::SEQUENTIAL);
        application->loadPlaylist("Bollywood Vibes");


        cout << "\n-- Play Previous in Sequential --\n";
        application->selectPlayStrategy(PlayStrategyType::SEQUENTIAL);
        application->loadPlaylist("Bollywood Vibes");

    } catch (const exception& error) {
        cerr << "Error: " << error.what() << endl;
    }
    return 0;
}