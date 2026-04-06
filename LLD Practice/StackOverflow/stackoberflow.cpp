#include<bits/stdc++.h>
using namespace std;

class User{
private:
    int id;
    string name;
    int reputationScore;

public:
    User(string name){
        this->id = id;
        this->name = name;
        this->reputationScore = 0;
    }
    void addPoints(int points){
        reputationScore+=points;
    }
};

class Comment{
public:
    static int nextId;
    int commentId;
    User* postedBy;
    string content;
public:
    Comment(User* user,string content){
        this->commentId = nextId;
        nextId++;
        this->postedBy = user;
        this->content = content;
    }
};
int Comment::nextId=0;

class Vote{
public:
    static int nextId;
    int tid;
    User* voter;
    VoteType type;
public:
    Vote(VoteType type,User* voter){
        this->type = type;
        this->voter = voter;
    }
    User* getVoter(){
        return this->voter;
    }
};
int Vote::nextId=0;

enum class VoteType{
    UPVOTE,
    DOWNVOTE
};

class Tag{
public:
    static int nextId;
    int tagId;
    string tag;

public:
    Tag(string tag){
        tagId = nextId;
        nextId++;
        this->tag = tag;
    }
};
int Tag::nextId=0;

class Commentable{
public:
    virtual void addComment(Comment* comment) = 0;
};

class Voteable{
public:
    virtual void addVote(Vote* vote) = 0;
    virtual bool hasAlreadyVoted(User* voter) = 0;
};

class Question : public Commentable,Voteable{
public:
    static int nextId;
    int qID;
    string description;
    User* author;
    vector<Comment*> comments;
    vector<Answer*> answers;
    vector<Tag*> tags;
    Answer* acceptedAnswer;
    vector<Vote*> votes;

public:
    Question(string description,User* author,vector<Tag*> tags){
        this->qID = nextId++;
        this->description = description;
        this->tags = tags;
    }
    void addAnswer(Answer* ans){
        answers.push_back(ans);
    }
    void markAcceptedAnswer(Answer* ans){
        acceptedAnswer = ans;
    }
    void addComment(Comment* comment) override {
        comments.push_back(comment);
    }
    void addTags(Tag* tag){
        tags.push_back(tag);
    }
    void addVote(Vote* vote) override {
        votes.push_back(vote);
    }
    bool hasAlreadyVoted(User* voter) override {
        for(auto vote : votes){
            if(vote->getVoter()==voter){
                return false;
            }
        }
        return true;
    }
};
int Question::nextId=0;

class Answer : public Commentable,Voteable{
public:
    static int nextId;
    int aID;
    string description;
    User* postedBy;
    vector<Comment*> comments;
    vector<Vote*> votes;
    Question* question;

public:
    Answer(string description,User* postedBy,Question* question){
        this->aID = nextId++;
        this->description = description;
        this->question = question;
    }
    void addComment(Comment* comment) override {
        comments.push_back(comment);
    }
    void addVote(Vote* vote) override {
        votes.push_back(vote);
    }
    bool hasAlreadyVoted(User* voter) override {
        for(auto vote : votes){
            if(vote->getVoter()==voter){
                return false;
            }
        }
        return true;
    }
};
int Answer::nextId=0;

class QuestionService{
public:
    Question* createQuestion(string description,User* user,vector<Tag*> tags){
        return new Question(description,user,tags);
    }
};

class AnswerService{
public:
    Answer* postAnswer(string description,User* user,Question* q){
        return new Answer(description,user,q);
    }
};

class CommentService{
public:
    void postComment(string content,User* user,Commentable* entity){
        Comment* comment =  new Comment(user,content);
        entity->addComment(comment);
        cout<<"Comment posted Successfully"<<endl;
    }
};

class VotingService{
public:
    void makeVote(VoteType type,User* voter,Voteable* entity){
        if(entity->hasAlreadyVoted(voter)){
            cout<<"You have already voted !!"<<endl;
            return;
        }
        Vote* vote = new Vote(type,voter);
        entity->addVote(vote);
        cout<<"You Voted Successfully !!"<<endl;
    }
};

class PointsService{
public:
    void addPoints(User* user,int points){
        user->addPoints(points);
    }
};

class StackOverflow{
private:
    static StackOverflow* instance;
    QuestionService* questionService;
    AnswerService* answerService;
    CommentService* commentService;
    VotingService* votingService;
    PointsService* pointsService;
    vector<Question*> questions;
    vector<User*> users;
    StackOverflow(){
        this->questionService = new QuestionService();
        this->answerService = new AnswerService();
        this->commentService = new CommentService();
        this->votingService = new VotingService();
        this->pointsService = new PointsService();
        questions = vector<Question*>();
        users = vector<User*> ();
    }
public:
    static StackOverflow* getInstance(){
        if(instance==NULL){
            instance = new StackOverflow();
        }
        return instance;
    }
    void registerUser(User* user){
        users.push_back(user);
    }
    Question* postQuestion(string description,User* author,vector<Tag*> tags){
        return questionService->createQuestion(description,author,tags);
    }
    void postAnswer(string content,User* user,Question* question){
        answerService->postAnswer(content,user,question);
    }
    void postComment(string content,User* user,Commentable* entity){
        commentService->postComment(content,user,entity);
    }
    void addVote(VoteType type,User* user,Voteable* entity){
        votingService->makeVote(type,user,entity);
    }
};

StackOverflow* StackOverflow::instance = NULL;

int main(){

    StackOverflow* stackOverflow = StackOverflow::getInstance();

    User* rajbir = new User("Rajbir");
    stackOverflow->registerUser(rajbir);

    Tag* tag1 = new Tag("Technology");
    Tag* tag2 = new Tag("AI");

    vector<Tag*> tags = {tag1,tag2};

    Question* question = stackOverflow->postQuestion("How to use ChatGPT?",rajbir,tags);
    stackOverflow->postAnswer("ChatGPT is a AI model",rajbir,question);
    stackOverflow->postComment("This is poor question",rajbir,question);

    

}