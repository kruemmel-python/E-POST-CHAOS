#pragma once
// The commentary queue feeds the HUD only. It also runs during voice chat.
void updateCaptions(){
    if(scene==Lobby||scene==Replay){radio::clear();return;}
    if((scene!=Round&&scene!=Result)||settings::visible)return;
    if(frame>radio::until)radio::caption.clear();
    if(!radio::caption.empty())return;
    auto m=radio::take();
    if(m.priority>=3)for(auto& q:radio::queue)if(q.priority<=m.priority)q.priority=0;
}
