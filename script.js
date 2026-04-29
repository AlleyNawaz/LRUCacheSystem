class Node {
    constructor(key, value) {
        this.key = key;
        this.value = value;
        this.prev = null;
        this.next = null;
    }
}

class LRUCache {
    constructor(capacity) {
        this.capacity = capacity;
        this.map = new Map(); // Simple map for logic, we will visualize it as chains
        this.head = new Node(0, 0);
        this.tail = new Node(0, 0);
        this.head.next = this.tail;
        this.tail.prev = this.head;
        this.size = 0;
        
        this.hits = 0;
        this.misses = 0;
    }

    insertFront(node) {
        node.prev = this.head;
        node.next = this.head.next;
        this.head.next.prev = node;
        this.head.next = node;
        this.size++;
    }

    unlink(node) {
        node.prev.next = node.next;
        node.next.prev = node.prev;
        node.prev = null;
        node.next = null;
        this.size--;
    }

    moveToFront(node) {
        this.unlink(node);
        this.insertFront(node);
    }

    removeLast() {
        if (this.tail.prev === this.head) return null;
        let lru = this.tail.prev;
        this.unlink(lru);
        return lru;
    }

    get(key) {
        if (this.map.has(key)) {
            let node = this.map.get(key);
            this.moveToFront(node);
            this.hits++;
            return { node: node, status: 'HIT' };
        } else {
            this.misses++;
            return { node: null, status: 'MISS' };
        }
    }

    put(key, value) {
        let status = '';
        let evictedNode = null;

        if (this.map.has(key)) {
            let node = this.map.get(key);
            node.value = value;
            this.moveToFront(node);
            status = 'UPDATE';
            return { status, evictedNode };
        }

        if (this.size >= this.capacity) {
            evictedNode = this.removeLast();
            this.map.delete(evictedNode.key);
        }

        let newNode = new Node(key, value);
        this.insertFront(newNode);
        this.map.set(key, newNode);
        status = 'NEW';
        
        return { status, evictedNode };
    }

    deleteKey(key) {
        if (this.map.has(key)) {
            let node = this.map.get(key);
            this.unlink(node);
            this.map.delete(key);
            return true;
        }
        return false;
    }

    getListArray() {
        let arr = [];
        let cur = this.head.next;
        while (cur !== this.tail) {
            arr.push(cur);
            cur = cur.next;
        }
        return arr;
    }
}

// --- UI Logic ---

let cache = new LRUCache(4);
let operationCounter = 0;

const dom = {
    capInput: document.getElementById('capacityInput'),
    setCapBtn: document.getElementById('setCapacityBtn'),
    keyInput: document.getElementById('keyInput'),
    valInput: document.getElementById('valueInput'),
    putBtn: document.getElementById('putBtn'),
    getBtn: document.getElementById('getBtn'),
    delBtn: document.getElementById('delBtn'),
    hitsEl: document.getElementById('hitsCount'),
    missesEl: document.getElementById('missesCount'),
    logList: document.getElementById('logList'),
    listContainer: document.getElementById('linkedListContainer'),
    mapContainer: document.getElementById('hashMapContainer'),
    capStatus: document.getElementById('capacityStatus')
};

function addLog(msg) {
    operationCounter++;
    const li = document.createElement('li');
    li.innerHTML = `[${operationCounter}] ${msg}`;
    dom.logList.insertBefore(li, dom.logList.firstChild);
}

function updateStats() {
    dom.hitsEl.textContent = cache.hits;
    dom.missesEl.textContent = cache.misses;
    dom.capStatus.textContent = `${cache.size} / ${cache.capacity}`;
}

async function renderVisualization(accessKey = null, evictKey = null) {
    // 1. Render Linked List
    dom.listContainer.innerHTML = '';
    const arr = cache.getListArray();
    
    for (let i = 0; i < arr.length; i++) {
        let node = arr[i];
        
        // Render node block
        let nodeEl = document.createElement('div');
        nodeEl.className = 'node';
        nodeEl.id = `node-${node.key}`;
        
        let rank = i === 0 ? 'MRU' : (i === arr.length - 1 ? 'LRU' : 'MID');
        
        nodeEl.innerHTML = `
            <div class="node-header">${rank}</div>
            <div class="node-body">{${node.key}: ${node.value}}</div>
        `;
        
        // Highlight logic
        if (accessKey === node.key) {
            nodeEl.classList.add('accessing');
            setTimeout(() => nodeEl.classList.remove('accessing'), 800);
        }

        dom.listContainer.appendChild(nodeEl);
        
        // Render connector if not last
        if (i < arr.length - 1) {
            let conn = document.createElement('div');
            conn.className = 'connector';
            conn.innerHTML = '⇌';
            dom.listContainer.appendChild(conn);
        }
    }

    // 2. Render Hash Map (Simulating buckets)
    dom.mapContainer.innerHTML = '';
    let buckets = {};
    for (let i = 0; i < cache.capacity * 2; i++) buckets[i] = [];
    
    for (let node of arr) {
        let hash = node.key % (cache.capacity * 2);
        buckets[hash].push(node);
    }

    for (let b in buckets) {
        if (buckets[b].length === 0) continue;
        
        let bucketEl = document.createElement('div');
        bucketEl.className = 'bucket';
        bucketEl.innerHTML = `<div class="bucket-header">Bucket ${b}</div>`;
        
        let chainEl = document.createElement('div');
        chainEl.className = 'bucket-chain';
        
        for (let node of buckets[b]) {
            let chainNode = document.createElement('div');
            chainNode.className = 'chain-node';
            chainNode.textContent = `K:${node.key} → ❖`;
            chainEl.appendChild(chainNode);
        }
        
        bucketEl.appendChild(chainEl);
        dom.mapContainer.appendChild(bucketEl);
    }
}

// Events
dom.setCapBtn.addEventListener('click', () => {
    let cap = parseInt(dom.capInput.value);
    if (isNaN(cap) || cap < 1) return alert('Invalid capacity');
    cache = new LRUCache(cap);
    addLog(`Cache Resized to Capacity: ${cap}`);
    updateStats();
    renderVisualization();
});

dom.putBtn.addEventListener('click', () => {
    let key = parseInt(dom.keyInput.value);
    let val = dom.valInput.value;
    if (isNaN(key) || val === '') return alert('Enter valid Key and Value');
    
    let res = cache.put(key, val);
    
    if (res.status === 'UPDATE') addLog(`PUT: Updated Key=${key} to Val=${val}`);
    else addLog(`PUT: Inserted Key=${key}, Val=${val}`);
    
    if (res.evictedNode) {
        addLog(`EVICT: Removed LRU Key=${res.evictedNode.key}`);
    }
    
    updateStats();
    renderVisualization(key);
});

dom.getBtn.addEventListener('click', () => {
    let key = parseInt(dom.keyInput.value);
    if (isNaN(key)) return alert('Enter valid Key');
    
    let res = cache.get(key);
    
    if (res.status === 'HIT') {
        addLog(`GET HIT: Found Key=${key} (Val=${res.node.value})`);
    } else {
        addLog(`GET MISS: Key=${key} not found`);
    }
    
    updateStats();
    renderVisualization(key);
});

dom.delBtn.addEventListener('click', () => {
    let key = parseInt(dom.keyInput.value);
    if (isNaN(key)) return alert('Enter valid Key');
    
    let success = cache.deleteKey(key);
    if (success) addLog(`DELETE: Removed Key=${key}`);
    else addLog(`DELETE FAILED: Key=${key} not found`);
    
    updateStats();
    renderVisualization();
});

// Initial Render
addLog('System Initialized.');
updateStats();
renderVisualization();
