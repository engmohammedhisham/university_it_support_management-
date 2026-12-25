const $=(s,r=document)=>r.querySelector(s),$$=(s,r=document)=>[...r.querySelectorAll(s)];
const slides=$$('.slide');let cur=0;
function fit(){const s=Math.min(innerWidth/1280,(innerHeight-30)/720);$('#stage').style.transform=`translate(-50%,-50%) scale(${s})`}
addEventListener('resize',fit);fit();
function go(n){cur=Math.max(0,Math.min(slides.length-1,n));slides.forEach((s,i)=>s.classList.toggle('on',i==cur));
 $('#bar').style.width=(cur+1)/slides.length*100+'%';$('#cnt').textContent=(cur+1)+' / '+slides.length;
 const v=$('video');if(cur!=slides.length-1)v.pause();else{$('#fin').classList.remove('flash');void $('#fin').offsetWidth;$('#fin').classList.add('flash');v.currentTime=0;v.muted=false;v.play().catch(()=>{v.muted=true;v.play().catch(()=>{})})}
 $$('.cn',slides[cur]).forEach(e=>{let n=+e.dataset.n,i=0;clearInterval(e.t);e.t=setInterval(()=>{e.textContent=++i;if(i>=n)clearInterval(e.t)},900/n)})}
$('#prev').onclick=()=>go(cur-1);$('#next').onclick=()=>go(cur+1);
function fs(){document.fullscreenElement?document.exitFullscreen():document.documentElement.requestFullscreen()}
$('#fs').onclick=fs;
$('#ovb').onclick=ov;function ov(){const o=$('#ov');o.classList.toggle('on');o.innerHTML=slides.map((s,i)=>`<div onclick="go(${i});ov()">${i+1}. ${s.dataset.t}</div>`).join('')}
addEventListener('keydown',e=>{if(e.target.tagName=='VIDEO'&&e.key==' ')return;if(e.key=='Escape'&&$('#ov').classList.contains('on'))ov();
 if(['ArrowRight','PageDown',' '].includes(e.key))go(cur+1);else if(['ArrowLeft','PageUp'].includes(e.key))go(cur-1);
 else if(e.key=='f'||e.key=='F')fs();else if(e.key=='o'||e.key=='O')ov();else if(e.key=='Home')go(0);else if(e.key=='End')go(slides.length-1)});
/* Architecture */
const M={Organizer:['Organizer (src/system)','The controller. Owns Locations, Problem_Configuration, Cancellation_Records, All_Tickets, All_Requests, All_Technicians, ITUnit, Completed_Tickets, Cancelled_Tickets. Runs the minute loop in runSimpleSimulator and writes the output file.','Uses: FileLoader, UI, ITUnit, all lists'],
FileLoader:['FileLoader (src/system)','Reads the input file in order: locations, problem configurations (PC, category, duration), ST/GT counts, requests (UR has an extra priority), then cancellation records. Validates every field and returns false on bad input.','Calls Organizer setters'],
ITUnit:['ITUnit (src/system)','The IT desk. Holds Waiting_NR, Waiting_SR, Waiting_UR and TechnicianLists. Methods: addWaitingTicket, assignWaitingTickets, completeDueServices, cancelTicket.','Uses: waiting lists, TechnicianLists, Problem_Configuration'],
Lists:['Lists (include/lists)','Queue/PriorityQueue subclasses: All_Requests, All_Tickets, Waiting_NR/SR (FIFO), Waiting_UR (PQ by PR desc, QT asc, RID asc), Completed_Tickets (PQ by FT, RID), Cancelled_Tickets, TechnicianLists (FreeST, FreeGT by ID; Busy by finish time).','Built on Queue.h / PriorityQueue.h'],
Core:['Core (src/core)','Ticket (type NR/SR/UR, status New/Waiting/In_Service/Completed/Canceled, times QT/AT/ST/FT), Technician (ST or GT, FREE/BUSY, busy-time total), Location, ProblemConfiguration (category B for NR/UR, H for SR), CancellationRecord.','Used by every other module'],
UI:['UI (src/ui)','Console interface: chooseMode (Interactive / Silent), readFileNames, showState each minute, showEnd summary.','Called by Organizer and main']};
$('#mods').innerHTML=Object.keys(M).map(k=>`<div class="mod" data-k="${k}">${k}</div>`).join('');
$$('.mod').forEach(m=>m.onclick=()=>{$$('.mod').forEach(x=>x.classList.remove('sel'));m.classList.add('sel');const d=M[m.dataset.k];
 $('#mdet').innerHTML=`<h2>${d[0]}</h2><p>${d[1]}</p><p style="color:var(--c);margin-top:10px">&#8594; ${d[2]}</p>`});
$('.mod').click();
/* Code explorer */
const C={assign:{t:'ITUnit::assignWaitingTickets (UR loop)',l:[['while (waitingUR.peek(ticket)){','Look at the best waiting UR without removing it. Returns false when empty.'],['  problem = configurations.findByPC(ticket->getPC());','Params: ticket PC. Returns the ProblemConfiguration (duration, category).'],['  if (problem == nullptr || !problem->isValidFor(UR)) break;','UR needs a category B problem; otherwise stop.'],['  technician = technicians.getNextFreeGT();','UR tries a General Technician first.'],['  if (technician == nullptr) technician = technicians.getNextFreeST();','Falls back to a Specialist Technician.'],['  if (technician == nullptr) break;','No free technician: tickets keep waiting.'],['  technicians.assignTicket(technician, ticket, currentTime, problem->getDuration());','Sets AT=ST=now, FT=now+duration, moves technician Free to Busy.'],['  waitingUR.dequeue(removed);','Removes the same ticket from the PQ, then assigned++.'],['}','SR then uses FCFS with ST only; NR FCFS with GT only.']]},
ins:{t:'PriorityQueue::insert (sorted linked list)',l:[['if (isEmpty() || compare(value, front->data)){','Empty queue or new value beats the front: insert at head.'],['  newNode->next = front; front = newNode;','Pointer change: new node points to old front.'],['} else {','Otherwise walk the list.'],['  while (current->next != nullptr && !compare(value, current->next->data))','Advance while the next node still ranks ahead of the new value.'],['    current = current->next;','Linear scan: O(n) insert, O(1) dequeue.'],['  newNode->next = current->next; current->next = newNode;','Splice the node in between two nodes.']]},
cmp:{t:'Waiting_UR::compare',l:[['if (first->getPR() != second->getPR())','Higher priority first.'],['  return first->getPR() > second->getPR();','PR descending.'],['if (first->getQT() != second->getQT())','Tie on PR: earlier arrival first.'],['  return first->getQT() < second->getQT();','QT ascending.'],['return first->getR_id() < second->getR_id();','Final tie-break: smaller RID.']]},
can:{t:'Ticket::cancel',l:[['if (T != NR || currentTime < qt) return false;','Only NR tickets can be cancelled, never before arrival.'],['if (s == Waiting){ s = Canceled; return true; }','A waiting NR can always be cancelled.'],['if (s == In_Service && currentTime > st && currentTime < ft){','In-service NR: only strictly between start and finish.'],['  s = Canceled; return true; }','Technician is released immediately by ITUnit::cancelTicket.'],['return false;','Otherwise ignored (e.g. cancel at the finish minute).']]}};
const hi=s=>s.replace(/</g,'&lt;').replace(/\b(if|else|while|return|break|true|false|nullptr)\b/g,'<span class=k>$1</span>').replace(/\b(\w+)(?=\()/g,'<span class=f>$1</span>');
function showCode(k){$('#ct').textContent=C[k].t;$('#code').innerHTML=C[k].l.map((x,i)=>`<span class="ln" data-i="${i}">${hi(x[0])}</span>`).join('');
 $$('.ln').forEach(l=>l.onclick=()=>{$$('.ln').forEach(x=>x.classList.remove('hl'));l.classList.add('hl');$('#cx').textContent=C[k].l[l.dataset.i][1]})
 $('#cx').textContent='Click a line to see what it does.'}
$$('[data-code]').forEach(b=>b.onclick=()=>showCode(b.dataset.code));showCode('assign');
/* Queue demo */
let fifo=[],pq=[],rid=100;const cmp=(a,b)=>a.pr!=b.pr?a.pr>b.pr:a.qt!=b.qt?a.qt<b.qt:a.rid<b.rid;
const nd=(t,f)=>`<span class="node ${f?'first':''}">${t}</span>`,ar='<span class="arr">&#8594;</span>';
function draw(msg){$('#fifo').innerHTML=fifo.length?fifo.map((r,i)=>nd('RID '+r,i==0)).join(ar)+ar+' null':'(empty)';
 $('#pq').innerHTML=pq.length?pq.map((t,i)=>nd(`RID ${t.rid}<br>PR ${t.pr} QT ${t.qt}`,i==0)).join(ar)+ar+' null':'(empty)';if(msg)$('#dmsg').textContent=msg}
$('#enq').onclick=()=>{fifo.push(++rid);draw(`enqueue: node linked after rear (SR/NR are FCFS). Front is RID ${fifo[0]}.`)};
$('#deq').onclick=()=>{if(!fifo.length)return draw('Queue empty: dequeue returns false.');draw(`dequeue: front RID ${fifo.shift()} removed, front moves to next.`)};
$('#ins').onclick=()=>{const t={rid:++rid,pr:1+Math.floor(Math.random()*10),qt:1+Math.floor(Math.random()*5)};let i=0;while(i<pq.length&&!cmp(t,pq[i]))i++;pq.splice(i,0,t);
 draw(`insert RID ${t.rid} (PR ${t.pr}, QT ${t.qt}) at position ${i}: scan stops where compare(new, next) is true. Head is RID ${pq[0].rid}.`)};
$('#pdq').onclick=()=>{if(!pq.length)return draw('PQ empty.');const t=pq.shift();draw(`dequeue RID ${t.rid}: highest PR, then earliest QT, then smallest RID is served first.`)};
$('#clr').onclick=()=>{fifo=[];pq=[];draw('Cleared.')};draw('Add tickets and watch pointers and order change.');
/* Workflow */
const W=[['Start','Input loaded: 3 locations, 3 problems (B3, B4, H5), 1 ST + 2 GT, 4 requests, 1 cancellation (CT 3, RID 4).','Technicians: T1=ST, T2=GT, T3=GT'],
['Minute 1','1) no services due. 2) Arrivals: RID 1 (NR), 2 (SR), 3 (UR, PR 9). 3) no cancellations. 4) Assign: UR 3 goes to GT T2 (ends 4), SR 2 to ST T1 (ends 6), NR 1 to GT T3 (ends 4).','Busy: T2, T1, T3'],
['Minute 2','Arrival: NR 4. No free GT, so it waits in Waiting_NR.','Waiting NR: [4]'],
['Minute 3','Cancellation record (3, RID 4): ticket is a waiting NR, so it moves to Cancelled_Tickets.','Cancelled: [4]'],
['Minute 4','Completion first: T2 and T3 finish (FT 4) and return to free lists; tickets enter Completed_Tickets sorted by FT, RID.','Completed: 1, 3'],
['Minute 6','T1 finishes SR 2 (FT 6). All inputs consumed and no one busy: loop ends. Simulation time 6.','Completed: 1, 3, 2']];
let wi=0;function wdraw(){$('#wt').textContent=W[wi][0];$('#wd').textContent=W[wi][1];$('#ws').textContent=W[wi][2];$$('.stg').forEach((s,i)=>s.style.opacity=wi==0?.5:1)}
$('#wp').onclick=()=>{wi=Math.max(0,wi-1);wdraw()};$('#wn').onclick=()=>{wi=Math.min(W.length-1,wi+1);wdraw()};wdraw();
/* Tests */
const T=[['Professor sample','Input above. Expected: FT rows 4/1, 4/3, 6/2; Requests 4, Completed 3, Cancelled 1, Simulation time 6, Utilisation 61.11%.'],
['Waiting NR cancellation','Cancel a waiting NR: ticket becomes Canceled and goes to Cancelled_Tickets (Ticket tests).'],
['In-service NR cancellation','Allowed only when ST < CT < FT; technician is released immediately.'],
['Cancel at finish minute','Ignored: completions are processed before cancellations (README: cancellation at completion minute is ignored).'],
['Invalid input files','invalid_lid, invalid_category, invalid_pc inputs make load() return false.'],
['Zero requests','phase2_zero_requests.txt is handled without error.']];
$('#tl').innerHTML=T.map((t,i)=>`<div class="q" data-i="${i}">${t[0]} <small style="color:var(--m)">(click to reveal)</small></div>`).join('');
$$('#tl .q').forEach(q=>q.onclick=()=>{q.classList.toggle('ok');q.innerHTML=q.classList.contains('ok')?T[q.dataset.i][0]+'<br><small>'+T[q.dataset.i][1]+'</small>':T[q.dataset.i][0]})
const Q=[['Which ticket types can be cancelled?',['NR only','SR only','Any type'],0],['Which technician does UR try first?',['ST','GT','Lowest busy time'],1],['At the same minute, what runs first?',['Cancellations','Arrivals','Service completions'],2]];
$('#quiz').innerHTML=Q.map((q,i)=>`<b>${i+1}. ${q[0]}</b>`+q[1].map((o,j)=>`<div class="q" data-q="${i}" data-j="${j}">${o}</div>`).join('')).join('');
$$('#quiz .q').forEach(o=>o.onclick=()=>o.classList.add(Q[o.dataset.q][2]==o.dataset.j?'ok':'bad'));
const CS=[['1 Professor official sample','4 req (NR 2, SR 1, UR 1)','3 done, 1 cancelled','time 6','61.11%'],['2 UR priority ties, no free techs','5 req (NR 1, SR 1, UR 3)','5 done, 0 cancelled','time 6','61.11%'],['3 Waiting cancellation and ignored cancellations','4 req (NR 2, SR 1, UR 1)','2 done, 2 cancelled','time 5','70.00%'],['4 In-service NR cancellation','2 req (NR 2)','1 done, 1 cancelled','time 8','87.50%'],['5 Same-minute arrival and service-finish cancellation','2 req (NR 2)','1 done, 1 cancelled','time 3','66.67%'],['6 Zero requests, future unknown cancellation','0 req','0 done, 0 cancelled','time 3','0.00%']];
$('#cases').innerHTML='<table style="width:100%"><tr><th>Case</th><th>Requests</th><th>Outcome</th><th>Sim.</th><th>Util.</th></tr>'+CS.map((c,i)=>`<tr class="q" data-i="${i}" style="cursor:pointer">${c.map(x=>'<td>'+x+'</td>').join('')}</tr>`).join('')+'</table>';
$$('#cases tr.q').forEach(r=>r.onclick=()=>{$$('#cases tr.q').forEach(x=>x.classList.remove('ok'));r.classList.add('ok');$('#cdet').textContent='Case '+CS[r.dataset.i][0]+': '+CS[r.dataset.i][2]+', simulation ended at '+CS[r.dataset.i][3].replace('time ','minute ')+', average technician utilisation '+CS[r.dataset.i][4]+'.'});
$('#cdet').textContent='Click a case to see its result.';
go(0);

/* Keyboard interaction */
let ki=-1,ks=-1;
addEventListener('keydown',e=>{if(e.ctrlKey||e.metaKey||e.altKey)return;const sl=slides[cur],v=$('video',sl);
 if(ks!=cur){ks=cur;ki=-1}
 const els=$$('button,.mod,.ln,.q',sl);
 if(e.key=='ArrowDown'||e.key=='ArrowUp'){e.preventDefault();if(!els.length)return;
  ki=ki<0?0:(ki+(e.key=='ArrowDown'?1:-1)+els.length)%els.length;
  $$('.kb').forEach(x=>x.classList.remove('kb'));const t=els[ki];t.classList.add('kb');t.scrollIntoView({block:'nearest'});if(t.classList.contains('ln'))t.click()}
 else if(e.key=='Enter'){e.preventDefault();document.activeElement.blur();if(v)v.paused?v.play():v.pause();else els[ki]?.click();$$('.kb').forEach(x=>x.classList.remove('kb'));const n=$$('button,.mod,.ln,.q',sl)[ki];n?.classList.add('kb')}});
