#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <climits>
#include <chrono>
#include <cmath>
using namespace std;

vector<vector<pair<int,int>>> graph;
int numNodes = 4;

// ============ DIJKSTRA ============
vector<int> dijk_path;
int dijk_cost;

void dijkstra(int src, int dst) {
    vector<int> dist(numNodes, INT_MAX);
    vector<int> prev(numNodes, -1);
    vector<bool> visited(numNodes, false);
    dist[src] = 0;

    for (int i = 0; i < numNodes; i++) {
        // Find min distance unvisited node
        int u = -1;
        for (int v = 0; v < numNodes; v++)
            if (!visited[v] && (u == -1 || dist[v] < dist[u]))
                u = v;

        if (u == -1 || dist[u] == INT_MAX) break;
        visited[u] = true;

        for (auto& e : graph[u]) {
            int v = e.first, w = e.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
            }
        }
    }

    // Reconstruct path
    dijk_path.clear();
    dijk_cost = dist[dst];
    for (int v = dst; v != -1; v = prev[v])
        dijk_path.insert(dijk_path.begin(), v);
}

// ============ FLOYD-WARSHALL ============
vector<int> floyd_path;
int floyd_cost;

void floydWarshall(int src, int dst) {
    // Initialize distance matrix
    vector<vector<int>> dist(numNodes, vector<int>(numNodes, INT_MAX));
    vector<vector<int>> next(numNodes, vector<int>(numNodes, -1));

    for (int i = 0; i < numNodes; i++) dist[i][i] = 0;

    for (int u = 0; u < numNodes; u++)
        for (auto& e : graph[u]) {
            dist[u][e.first] = e.second;
            next[u][e.first] = e.first;
        }

    // Floyd-Warshall
    for (int k = 0; k < numNodes; k++)
        for (int i = 0; i < numNodes; i++)
            for (int j = 0; j < numNodes; j++)
                if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX)
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next[i][j] = next[i][k];
                    }

    // Reconstruct path
    floyd_path.clear();
    floyd_cost = dist[src][dst];
    if (next[src][dst] == -1) return;
    int cur = src;
    while (cur != dst) {
        floyd_path.push_back(cur);
        cur = next[cur][dst];
    }
    floyd_path.push_back(dst);
}

string pathStr(vector<int>& p) {
    string s = "";
    for (int i = 0; i < (int)p.size(); i++) {
        s += to_string(p[i]);
        if (i < (int)p.size()-1) s += "->";
    }
    return s;
}

void drawLine(sf::RenderWindow& w, sf::Vector2f a, sf::Vector2f b, sf::Color c, float t=3.f) {
    sf::Vector2f d = b-a;
    float len = sqrt(d.x*d.x+d.y*d.y);
    sf::RectangleShape line({len,t});
    line.setFillColor(c); line.setPosition(a);
    line.setRotation(sf::degrees(atan2(d.y,d.x)*180.f/3.14159f));
    w.draw(line);
}

void drawCastle(sf::RenderWindow& win, sf::Vector2f pos, sf::Color col) {
    sf::RectangleShape base({60,50});
    base.setFillColor(col); base.setOutlineColor(sf::Color::White); base.setOutlineThickness(2);
    base.setPosition({pos.x-30, pos.y-25}); win.draw(base);
    for (int i=0;i<3;i++) {
        sf::RectangleShape tower({16,22});
        tower.setFillColor(col); tower.setOutlineColor(sf::Color::White); tower.setOutlineThickness(2);
        tower.setPosition({pos.x-30.f+i*22.f, pos.y-47.f}); win.draw(tower);
    }
    sf::RectangleShape door({16,20});
    door.setFillColor(sf::Color(20,10,30));
    door.setPosition({pos.x-8, pos.y-20}); win.draw(door);
}

void drawNode(sf::RenderWindow& win, sf::Font& font, sf::Vector2f pos, int idx, sf::Color col, string label) {
    sf::CircleShape c(42);
    c.setFillColor(col); c.setOutlineColor(sf::Color::White); c.setOutlineThickness(3);
    c.setOrigin({42,42}); c.setPosition(pos); win.draw(c);
    sf::Text num(font, to_string(idx), 22);
    num.setFillColor(sf::Color::White); num.setStyle(sf::Text::Bold);
    num.setPosition({pos.x-8, pos.y-14}); win.draw(num);
    sf::Text lbl(font, label, 13);
    lbl.setFillColor(sf::Color(220,220,220));
    lbl.setPosition({pos.x-30, pos.y+47}); win.draw(lbl);
}

void drawKnight(sf::RenderWindow& win, sf::Vector2f pos) {
    sf::RectangleShape body({22,28});
    body.setFillColor(sf::Color(150,150,180)); body.setOutlineColor(sf::Color::White); body.setOutlineThickness(1);
    body.setPosition({pos.x-11, pos.y-14}); win.draw(body);
    sf::CircleShape head(11);
    head.setFillColor(sf::Color(150,150,180)); head.setOutlineColor(sf::Color::White); head.setOutlineThickness(1);
    head.setOrigin({11,11}); head.setPosition({pos.x, pos.y-25}); win.draw(head);
    drawLine(win, {pos.x+11, pos.y-20}, {pos.x+25, pos.y-5}, sf::Color(200,200,255), 3.f);
}

void drawPrincess(sf::RenderWindow& win, sf::Vector2f pos) {
    sf::ConvexShape dress;
    dress.setPointCount(3);
    dress.setPoint(0, {pos.x, pos.y+20});
    dress.setPoint(1, {pos.x-18, pos.y-10});
    dress.setPoint(2, {pos.x+18, pos.y-10});
    dress.setFillColor(sf::Color(255,100,180)); dress.setOutlineColor(sf::Color::White); dress.setOutlineThickness(1);
    win.draw(dress);
    sf::CircleShape head(11);
    head.setFillColor(sf::Color(255,220,180)); head.setOutlineColor(sf::Color(150,100,50)); head.setOutlineThickness(2);
    head.setOrigin({11,11}); head.setPosition({pos.x, pos.y-22}); win.draw(head);
    sf::ConvexShape crown;
    crown.setPointCount(5);
    crown.setPoint(0, {pos.x-10, pos.y-33});
    crown.setPoint(1, {pos.x-10, pos.y-40});
    crown.setPoint(2, {pos.x, pos.y-36});
    crown.setPoint(3, {pos.x+10, pos.y-40});
    crown.setPoint(4, {pos.x+10, pos.y-33});
    crown.setFillColor(sf::Color(255,215,0)); win.draw(crown);
}

void runAlgorithms(int src, int dst, string& dijkRes, string& floydRes, string& dijkT, string& floydT, vector<int>& dijkPath, vector<int>& floydPath) {
    auto t1=chrono::high_resolution_clock::now();
    dijkstra(src, dst);
    auto t2=chrono::high_resolution_clock::now();

    auto t3=chrono::high_resolution_clock::now();
    floydWarshall(src, dst);
    auto t4=chrono::high_resolution_clock::now();

    dijkPath = dijk_path;
    floydPath = floyd_path;

    dijkRes  = "Cost:"+to_string(dijk_cost)+"  Path:"+pathStr(dijk_path);
    floydRes = "Cost:"+to_string(floyd_cost)+" Path:"+pathStr(floyd_path);
    dijkT  = "Time: "+to_string(chrono::duration<double,micro>(t2-t1).count())+" us";
    floydT = "Time: "+to_string(chrono::duration<double,micro>(t4-t3).count())+" us";
}

bool isMouseOver(sf::RectangleShape& btn, sf::Vector2i mp) {
    auto p = btn.getPosition(); auto s = btn.getSize();
    return mp.x>=p.x && mp.x<=p.x+s.x && mp.y>=p.y && mp.y<=p.y+s.y;
}

int main() {
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    float W = desktop.size.x;
    float H = desktop.size.y;

    sf::RenderWindow window(desktop, "Princess Escape - Dijkstra vs Floyd-Warshall", sf::State::Fullscreen);
    sf::Font font;
    if (!font.openFromFile("/System/Library/Fonts/Helvetica.ttc")) return -1;

    vector<vector<vector<pair<int,int>>>> testCases = {
        {{{1,3},{2,2}}, {{3,5}}, {{3,1}}, {}},
        {{{1,4},{2,1}}, {{3,2}}, {{3,3}}, {}},
        {{{1,3},{2,5}}, {{3,2}}, {{3,1}}, {}}
    };
    vector<string> tcNames = {"Test Case 1","Test Case 2","Test Case 3"};

    int currentTC=0, src=0, dst=3;
    auto loadTC = [&](int tc) { graph.clear(); graph=testCases[tc]; };
    loadTC(0);

    vector<sf::Vector2f> pos={
        {W*0.15f, H*0.5f},
        {W*0.45f, H*0.25f},
        {W*0.45f, H*0.75f},
        {W*0.75f, H*0.5f}
    };
    vector<string> labels={"Kingdom","Path A","Path B","Tower"};
    vector<sf::Color> nodeColors={sf::Color(40,160,40),sf::Color(70,130,210),sf::Color(70,130,210),sf::Color(160,40,40)};

    string dijkRes="",floydRes="",dijkT="",floydT="";
    vector<int> dijkPath, floydPath;
    bool solved=false;

    float animT=0; bool animating=false; bool rescued=false;
    int animStep=0;
    sf::Vector2f knightPos=pos[0];
    vector<int> animPath;
    float bannerAlpha=0, starTimer=0;

    sf::Clock clock;

    vector<sf::RectangleShape> tcBtns(3);
    for (int i=0;i<3;i++) {
        tcBtns[i].setSize({150,35});
        tcBtns[i].setPosition({W*0.6f+i*160.f, 10.f});
        tcBtns[i].setOutlineThickness(2);
    }
    sf::RectangleShape solveBtn({160,42});
    solveBtn.setPosition({20,H-55}); solveBtn.setFillColor(sf::Color(30,120,30));
    solveBtn.setOutlineColor(sf::Color::White); solveBtn.setOutlineThickness(2);
    sf::RectangleShape resetBtn({160,42});
    resetBtn.setPosition({200,H-55}); resetBtn.setFillColor(sf::Color(120,30,30));
    resetBtn.setOutlineColor(sf::Color::White); resetBtn.setOutlineThickness(2);
    sf::RectangleShape exitBtn({100,42});
    exitBtn.setPosition({W-120,H-55}); exitBtn.setFillColor(sf::Color(80,80,80));
    exitBtn.setOutlineColor(sf::Color::White); exitBtn.setOutlineThickness(2);

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        starTimer += dt;
        sf::Vector2i mousePos = sf::Mouse::getPosition(window);

        if (animating) {
            animT += dt * 1.2f;
            if (animT >= 1.f) {
                animT=0; animStep++;
                if (animStep >= (int)animPath.size()-1) {
                    animating=false;
                    knightPos=pos[animPath.back()];
                    rescued=true; bannerAlpha=0;
                }
            }
            if (animating && animStep < (int)animPath.size()-1)
                knightPos = pos[animPath[animStep]] + (pos[animPath[animStep+1]]-pos[animPath[animStep]])*animT;
        }

        if (rescued && bannerAlpha < 255) bannerAlpha = min(255.f, bannerAlpha+150*dt);

        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            if (auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (click->button == sf::Mouse::Button::Left) {
                    for (int i=0;i<3;i++) {
                        if (isMouseOver(tcBtns[i], mousePos)) {
                            currentTC=i; loadTC(i);
                            solved=false; rescued=false; dijkRes=floydRes=dijkT=floydT="";
                            dijkPath.clear(); floydPath.clear();
                            animating=false; knightPos=pos[0];
                        }
                    }
                    if (isMouseOver(solveBtn, mousePos) && !solved) {
                        runAlgorithms(src,dst,dijkRes,floydRes,dijkT,floydT,dijkPath,floydPath);
                        solved=true; rescued=false;
                        animPath=dijkPath; animStep=0; animT=0; animating=true;
                        knightPos=pos[0];
                    }
                    if (isMouseOver(resetBtn, mousePos)) {
                        solved=false; rescued=false; dijkRes=floydRes=dijkT=floydT="";
                        dijkPath.clear(); floydPath.clear();
                        animating=false; knightPos=pos[0];
                    }
                    if (isMouseOver(exitBtn, mousePos)) window.close();
                }
            }
            if (auto* k = event->getIf<sf::Event::KeyPressed>()) {
                if (k->code == sf::Keyboard::Key::Escape) window.close();
                if (k->code == sf::Keyboard::Key::Space && !solved) {
                    runAlgorithms(src,dst,dijkRes,floydRes,dijkT,floydT,dijkPath,floydPath);
                    solved=true; rescued=false;
                    animPath=dijkPath; animStep=0; animT=0; animating=true;
                    knightPos=pos[0];
                }
                if (k->code == sf::Keyboard::Key::R) {
                    solved=false; rescued=false; dijkRes=floydRes=dijkT=floydT="";
                    dijkPath.clear(); floydPath.clear();
                    animating=false; knightPos=pos[0];
                }
            }
        }

        window.clear(sf::Color(8,8,25));

        // Stars
        srand(42);
        for (int i=0;i<150;i++) {
            uint8_t twinkle=(uint8_t)(100+rand()%155);
            sf::CircleShape star(rand()%2==0?1.f:1.5f);
            star.setFillColor(sf::Color(twinkle,twinkle,255,twinkle));
            star.setPosition({(float)(rand()%(int)W),(float)(rand()%(int)H)});
            window.draw(star);
        }

        // Moon
        sf::CircleShape moon(40);
        moon.setFillColor(sf::Color(255,240,180));
        moon.setPosition({W-120,30}); window.draw(moon);
        sf::CircleShape moonShadow(35);
        moonShadow.setFillColor(sf::Color(8,8,25));
        moonShadow.setPosition({W-105,25}); window.draw(moonShadow);

        // Ground
        sf::RectangleShape ground({W,20});
        ground.setFillColor(sf::Color(20,60,20));
        ground.setPosition({0,H-70}); window.draw(ground);

        // Edges
        for (int i=0;i<numNodes;i++)
            for (auto& e:graph[i])
                drawLine(window,pos[i],pos[e.first],sf::Color(60,60,90),2.f);

        // Dijkstra path (red)
        if (solved && dijkPath.size()>1)
            for (int i=0;i<(int)dijkPath.size()-1;i++)
                drawLine(window,pos[dijkPath[i]],pos[dijkPath[i+1]],sf::Color(255,80,80),7.f);

        // Floyd path (green)
        if (solved && floydPath.size()>1)
            for (int i=0;i<(int)floydPath.size()-1;i++)
                drawLine(window,pos[floydPath[i]],pos[floydPath[i+1]],sf::Color(80,255,80),4.f);

        // Weights
        for (int i=0;i<numNodes;i++)
            for (auto& e:graph[i]) {
                sf::CircleShape wbg(14);
                wbg.setFillColor(sf::Color(40,40,80));
                wbg.setOrigin({14,14});
                wbg.setPosition({(pos[i].x+pos[e.first].x)/2,(pos[i].y+pos[e.first].y)/2});
                window.draw(wbg);
                sf::Text wt(font,to_string(e.second),16);
                wt.setFillColor(sf::Color::Yellow); wt.setStyle(sf::Text::Bold);
                wt.setPosition({(pos[i].x+pos[e.first].x)/2-6,(pos[i].y+pos[e.first].y)/2-12});
                window.draw(wt);
            }

        // Nodes
        for (int i=0;i<numNodes;i++)
            drawNode(window,font,pos[i],i,nodeColors[i],labels[i]);

        // Castle
        drawCastle(window,{pos[3].x,pos[3].y-55},sf::Color(100,80,120));

        // Princess
        drawPrincess(window,{pos[3].x+65,pos[3].y-10});

        // Knight
        drawKnight(window, knightPos);

        // Fireworks
        if (rescued) {
            srand((int)(starTimer*10));
            for (int i=0;i<20;i++) {
                sf::CircleShape spark(3);
                float angle=(rand()%360)*3.14159f/180.f;
                float dist=(float)(rand()%80+20);
                spark.setFillColor(sf::Color((uint8_t)(rand()%255),(uint8_t)(rand()%255),(uint8_t)(rand()%255),(uint8_t)bannerAlpha));
                spark.setPosition({pos[3].x+65+cos(angle)*dist,pos[3].y-20+sin(angle)*dist});
                window.draw(spark);
            }
        }

        // Title
        sf::RectangleShape titleBg({750,45});
        titleBg.setFillColor(sf::Color(0,0,0,150));
        titleBg.setPosition({10,5}); window.draw(titleBg);
        sf::Text title(font,"Princess Escape - Dijkstra vs Floyd-Warshall",24);
        title.setFillColor(sf::Color(255,215,0)); title.setStyle(sf::Text::Bold);
        title.setPosition({20,10}); window.draw(title);

        sf::Text tcLabel(font,"Current: "+tcNames[currentTC],16);
        tcLabel.setFillColor(sf::Color(255,180,80));
        tcLabel.setPosition({20,55}); window.draw(tcLabel);

        // Info Panel
        sf::RectangleShape infoBox({380,85});
        infoBox.setFillColor(sf::Color(0,0,0,180));
        infoBox.setOutlineColor(sf::Color(100,100,200));
        infoBox.setOutlineThickness(2);
        infoBox.setPosition({20,75}); window.draw(infoBox);
        sf::Text info1(font,"Dijkstra: Greedy - finds shortest from src",13);
        info1.setFillColor(sf::Color(255,100,100));
        info1.setPosition({28,80}); window.draw(info1);
        sf::Text info2(font,"Time Complexity: O(V^2)",13);
        info2.setFillColor(sf::Color(255,180,180));
        info2.setPosition({28,98}); window.draw(info2);
        sf::Text info3(font,"Floyd-Warshall: DP - finds ALL pairs shortest",13);
        info3.setFillColor(sf::Color(100,255,100));
        info3.setPosition({28,116}); window.draw(info3);
        sf::Text info4(font,"Time Complexity: O(V^3)",13);
        info4.setFillColor(sf::Color(180,255,180));
        info4.setPosition({28,134}); window.draw(info4);

        // TC Buttons
        for (int i=0;i<3;i++) {
            tcBtns[i].setFillColor(i==currentTC?sf::Color(80,80,200):sf::Color(30,30,80));
            tcBtns[i].setOutlineColor(i==currentTC?sf::Color::Yellow:sf::Color(100,100,150));
            window.draw(tcBtns[i]);
            sf::Text btxt(font,tcNames[i],14);
            btxt.setFillColor(sf::Color::White);
            btxt.setPosition({W*0.6f+10.f+i*160.f,20.f}); window.draw(btxt);
        }

        // Solve Reset Exit
        window.draw(solveBtn);
        sf::Text solveTxt(font,"SOLVE",18); solveTxt.setFillColor(sf::Color::White);
        solveTxt.setStyle(sf::Text::Bold); solveTxt.setPosition({72,H-47}); window.draw(solveTxt);
        window.draw(resetBtn);
        sf::Text resetTxt(font,"RESET",18); resetTxt.setFillColor(sf::Color::White);
        resetTxt.setStyle(sf::Text::Bold); resetTxt.setPosition({252,H-47}); window.draw(resetTxt);
        window.draw(exitBtn);
        sf::Text exitTxt(font,"EXIT",18); exitTxt.setFillColor(sf::Color::White);
        exitTxt.setStyle(sf::Text::Bold); exitTxt.setPosition({W-95,H-47}); window.draw(exitTxt);

        // Results
        if (solved) {
            sf::RectangleShape dijkBox({520,65});
            dijkBox.setFillColor(sf::Color(50,10,10,220));
            dijkBox.setOutlineColor(sf::Color(255,80,80)); dijkBox.setOutlineThickness(2);
            dijkBox.setPosition({5,H-135}); window.draw(dijkBox);
            sf::Text d0(font,"DIJKSTRA",16); d0.setFillColor(sf::Color(255,100,100));
            d0.setStyle(sf::Text::Bold); d0.setPosition({15,H-132}); window.draw(d0);
            sf::Text d1(font,dijkRes,13); d1.setFillColor(sf::Color::White);
            d1.setPosition({15,H-112}); window.draw(d1);
            sf::Text d2(font,dijkT,12); d2.setFillColor(sf::Color(255,180,180));
            d2.setPosition({15,H-93}); window.draw(d2);

            sf::RectangleShape floydBox({520,65});
            floydBox.setFillColor(sf::Color(10,50,10,220));
            floydBox.setOutlineColor(sf::Color(80,255,80)); floydBox.setOutlineThickness(2);
            floydBox.setPosition({540,H-135}); window.draw(floydBox);
            sf::Text f0(font,"FLOYD-WARSHALL",16); f0.setFillColor(sf::Color(80,255,80));
            f0.setStyle(sf::Text::Bold); f0.setPosition({550,H-132}); window.draw(f0);
            sf::Text f1(font,floydRes,13); f1.setFillColor(sf::Color::White);
            f1.setPosition({550,H-112}); window.draw(f1);
            sf::Text f2(font,floydT,12); f2.setFillColor(sf::Color(180,255,180));
            f2.setPosition({550,H-93}); window.draw(f2);
        }

        // Winner Banner
        if (rescued && bannerAlpha > 10) {
            sf::RectangleShape banner({600,100});
            banner.setFillColor(sf::Color(0,0,0,(uint8_t)(bannerAlpha*0.85f)));
            banner.setOutlineColor(sf::Color(255,215,0,(uint8_t)bannerAlpha));
            banner.setOutlineThickness(4);
            banner.setPosition({W/2-300,H/2-80}); window.draw(banner);
            sf::Text win1(font,"Princess Rescued!",36);
            win1.setFillColor(sf::Color(255,215,0,(uint8_t)bannerAlpha));
            win1.setStyle(sf::Text::Bold);
            win1.setPosition({W/2-160,H/2-70}); window.draw(win1);
            sf::Text win2(font,"The brave knight saved the day!",20);
            win2.setFillColor(sf::Color(255,255,255,(uint8_t)bannerAlpha));
            win2.setPosition({W/2-170,H/2-20}); window.draw(win2);
        }

        window.display();
    }
    return 0;
}
