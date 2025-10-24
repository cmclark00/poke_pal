// PokePal Web Interface JavaScript

const API_BASE = 'http://localhost:5000/api';

let currentPokemon = [];
let selectedSlot = null;

// DOM Elements
const connectBtn = document.getElementById('connect-btn');
const disconnectBtn = document.getElementById('disconnect-btn');
const statusElement = document.getElementById('connection-status');
const statusText = document.getElementById('status-text');
const deviceInfo = document.getElementById('device-info');
const pokemonList = document.getElementById('pokemon-list');
const searchInput = document.getElementById('search-input');
const genFilter = document.getElementById('gen-filter');
const refreshBtn = document.getElementById('refresh-btn');
const modal = document.getElementById('pokemon-modal');
const closeModal = document.querySelector('.close');

// Event Listeners
connectBtn.addEventListener('click', connectToDevice);
disconnectBtn.addEventListener('click', disconnectFromDevice);
refreshBtn.addEventListener('click', loadPokemon);
searchInput.addEventListener('input', filterPokemon);
genFilter.addEventListener('change', filterPokemon);
closeModal.addEventListener('click', () => modal.style.display = 'none');
window.addEventListener('click', (e) => {
    if (e.target === modal) {
        modal.style.display = 'none';
    }
});

// Initialize
checkConnectionStatus();

// Functions

async function checkConnectionStatus() {
    try {
        const response = await fetch(`${API_BASE}/status`);
        const data = await response.json();

        if (data.connected) {
            updateConnectionUI(true, data.info);
            loadPokemon();
        }
    } catch (error) {
        console.error('Error checking status:', error);
    }
}

async function connectToDevice() {
    try {
        const response = await fetch(`${API_BASE}/connect`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({})
        });

        const data = await response.json();

        if (data.status === 'connected') {
            updateConnectionUI(true, data.info);
            loadPokemon();
        } else {
            alert('Could not connect to PokePal device. Make sure it is plugged in via USB.');
        }
    } catch (error) {
        console.error('Connection error:', error);
        alert('Connection failed. Make sure the server is running.');
    }
}

async function disconnectFromDevice() {
    try {
        await fetch(`${API_BASE}/disconnect`, { method: 'POST' });
        updateConnectionUI(false);
        currentPokemon = [];
        renderPokemonList();
    } catch (error) {
        console.error('Disconnect error:', error);
    }
}

function updateConnectionUI(connected, info = null) {
    if (connected) {
        statusElement.className = 'status-connected';
        statusText.textContent = 'Connected';
        connectBtn.style.display = 'none';
        disconnectBtn.style.display = 'block';
        deviceInfo.style.display = 'block';

        if (info) {
            document.getElementById('device-name').textContent = info.device || 'PokePal';
            document.getElementById('pokemon-count').textContent = info.count || 0;
            document.getElementById('storage-capacity').textContent =
                `${info.count || 0} / ${info.max || 15000}`;
        }
    } else {
        statusElement.className = 'status-disconnected';
        statusText.textContent = 'Not Connected';
        connectBtn.style.display = 'block';
        disconnectBtn.style.display = 'none';
        deviceInfo.style.display = 'none';
    }
}

async function loadPokemon() {
    try {
        const response = await fetch(`${API_BASE}/pokemon`);
        const data = await response.json();

        if (data.pokemon) {
            currentPokemon = data.pokemon;
            document.getElementById('pokemon-count').textContent = data.count;
            renderPokemonList();
        }
    } catch (error) {
        console.error('Error loading Pokemon:', error);
    }
}

function renderPokemonList() {
    if (currentPokemon.length === 0) {
        pokemonList.innerHTML = `
            <div class="empty-state">
                <p>No Pokemon stored on device</p>
                <p class="hint">Trade Pokemon from your Game Boy games to get started!</p>
            </div>
        `;
        return;
    }

    pokemonList.innerHTML = currentPokemon.map(pokemon => {
        const displayName = pokemon.nickname || pokemon.species_name;
        const genClass = `gen${pokemon.generation}`;

        return `
            <div class="pokemon-card ${genClass}" onclick="showPokemonDetails(${pokemon.slot})">
                <div class="pokemon-header">
                    <div class="pokemon-name">${displayName}</div>
                    <div class="pokemon-level">Lv. ${pokemon.level}</div>
                </div>
                <div class="pokemon-info">
                    <div class="pokemon-info-row">
                        <span>Species:</span>
                        <span>${pokemon.species_name}</span>
                    </div>
                    <div class="pokemon-info-row">
                        <span>OT:</span>
                        <span>${pokemon.ot_name}</span>
                    </div>
                    <div class="pokemon-info-row">
                        <span>ID:</span>
                        <span>${String(pokemon.trainer_id).padStart(5, '0')}</span>
                    </div>
                    <div class="pokemon-info-row">
                        <span><span class="gen-badge ${genClass}">Gen ${pokemon.generation}</span></span>
                        <span>Exp: ${pokemon.exp.toLocaleString()}</span>
                    </div>
                </div>
            </div>
        `;
    }).join('');
}

function filterPokemon() {
    const searchTerm = searchInput.value.toLowerCase();
    const genFilterValue = genFilter.value;

    const filtered = currentPokemon.filter(pokemon => {
        const matchesSearch =
            pokemon.species_name.toLowerCase().includes(searchTerm) ||
            pokemon.nickname.toLowerCase().includes(searchTerm) ||
            pokemon.ot_name.toLowerCase().includes(searchTerm);

        const matchesGen =
            genFilterValue === 'all' ||
            pokemon.generation === parseInt(genFilterValue);

        return matchesSearch && matchesGen;
    });

    // Temporarily update the rendered list
    if (filtered.length === 0) {
        pokemonList.innerHTML = `
            <div class="empty-state">
                <p>No Pokemon match your search</p>
            </div>
        `;
        return;
    }

    pokemonList.innerHTML = filtered.map(pokemon => {
        const displayName = pokemon.nickname || pokemon.species_name;
        const genClass = `gen${pokemon.generation}`;

        return `
            <div class="pokemon-card ${genClass}" onclick="showPokemonDetails(${pokemon.slot})">
                <div class="pokemon-header">
                    <div class="pokemon-name">${displayName}</div>
                    <div class="pokemon-level">Lv. ${pokemon.level}</div>
                </div>
                <div class="pokemon-info">
                    <div class="pokemon-info-row">
                        <span>Species:</span>
                        <span>${pokemon.species_name}</span>
                    </div>
                    <div class="pokemon-info-row">
                        <span>OT:</span>
                        <span>${pokemon.ot_name}</span>
                    </div>
                    <div class="pokemon-info-row">
                        <span>ID:</span>
                        <span>${String(pokemon.trainer_id).padStart(5, '0')}</span>
                    </div>
                    <div class="pokemon-info-row">
                        <span><span class="gen-badge ${genClass}">Gen ${pokemon.generation}</span></span>
                        <span>Exp: ${pokemon.exp.toLocaleString()}</span>
                    </div>
                </div>
            </div>
        `;
    }).join('');
}

async function showPokemonDetails(slot) {
    selectedSlot = slot;
    const pokemon = currentPokemon.find(p => p.slot === slot);

    if (!pokemon) return;

    const genClass = `gen${pokemon.generation}`;
    const displayName = pokemon.nickname || pokemon.species_name;
    const timestamp = new Date(pokemon.timestamp * 1000).toLocaleString();

    const detailsHTML = `
        <div class="detail-section">
            <h2>${displayName}</h2>
            <span class="gen-badge ${genClass}">Generation ${pokemon.generation}</span>
        </div>

        <div class="detail-section">
            <h3>Basic Information</h3>
            <div class="detail-grid">
                <div class="detail-item">
                    <span class="detail-label">Species:</span>
                    <span>${pokemon.species_name}</span>
                </div>
                <div class="detail-item">
                    <span class="detail-label">Level:</span>
                    <span>${pokemon.level}</span>
                </div>
                <div class="detail-item">
                    <span class="detail-label">Nickname:</span>
                    <span>${pokemon.nickname || 'None'}</span>
                </div>
                <div class="detail-item">
                    <span class="detail-label">Experience:</span>
                    <span>${pokemon.exp.toLocaleString()}</span>
                </div>
            </div>
        </div>

        <div class="detail-section">
            <h3>Trainer Information</h3>
            <div class="detail-grid">
                <div class="detail-item">
                    <span class="detail-label">Original Trainer:</span>
                    <span>${pokemon.ot_name}</span>
                </div>
                <div class="detail-item">
                    <span class="detail-label">Trainer ID:</span>
                    <span>${String(pokemon.trainer_id).padStart(5, '0')}</span>
                </div>
            </div>
        </div>

        ${pokemon.generation === 2 ? `
        <div class="detail-section">
            <h3>Generation 2 Data</h3>
            <div class="detail-grid">
                <div class="detail-item">
                    <span class="detail-label">Held Item:</span>
                    <span>${pokemon.held_item || 'None'}</span>
                </div>
                <div class="detail-item">
                    <span class="detail-label">Friendship:</span>
                    <span>${pokemon.friendship || 0}</span>
                </div>
            </div>
        </div>
        ` : ''}

        <div class="detail-section">
            <h3>Storage Information</h3>
            <div class="detail-grid">
                <div class="detail-item">
                    <span class="detail-label">Slot:</span>
                    <span>${slot}</span>
                </div>
                <div class="detail-item">
                    <span class="detail-label">Stored:</span>
                    <span>${timestamp}</span>
                </div>
            </div>
        </div>

        <button class="btn delete-btn" onclick="deletePokemon(${slot})">
            Delete Pokemon
        </button>
    `;

    document.getElementById('pokemon-details').innerHTML = detailsHTML;
    modal.style.display = 'block';
}

async function deletePokemon(slot) {
    if (!confirm('Are you sure you want to delete this Pokemon? This cannot be undone.')) {
        return;
    }

    try {
        const response = await fetch(`${API_BASE}/pokemon/${slot}`, {
            method: 'DELETE'
        });

        if (response.ok) {
            modal.style.display = 'none';
            loadPokemon();
        } else {
            alert('Failed to delete Pokemon');
        }
    } catch (error) {
        console.error('Delete error:', error);
        alert('Error deleting Pokemon');
    }
}
