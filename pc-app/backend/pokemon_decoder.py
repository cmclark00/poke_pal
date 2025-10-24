"""
Pokemon Data Decoder

Decodes Pokemon data structures and provides human-readable information
"""

from typing import Dict, Any, List

# Gen 1 Pokemon species names (index to name mapping)
GEN1_SPECIES = {
    1: "Bulbasaur", 2: "Ivysaur", 3: "Venusaur", 4: "Charmander", 5: "Charmeleon",
    6: "Charizard", 7: "Squirtle", 8: "Wartortle", 9: "Blastoise", 10: "Caterpie",
    11: "Metapod", 12: "Butterfree", 13: "Weedle", 14: "Kakuna", 15: "Beedrill",
    16: "Pidgey", 17: "Pidgeotto", 18: "Pidgeot", 19: "Rattata", 20: "Raticate",
    21: "Spearow", 22: "Fearow", 23: "Ekans", 24: "Arbok", 25: "Pikachu",
    26: "Raichu", 27: "Sandshrew", 28: "Sandslash", 29: "Nidoran♀", 30: "Nidorina",
    31: "Nidoqueen", 32: "Nidoran♂", 33: "Nidorino", 34: "Nidoking", 35: "Clefairy",
    36: "Clefable", 37: "Vulpix", 38: "Ninetales", 39: "Jigglypuff", 40: "Wigglytuff",
    41: "Zubat", 42: "Golbat", 43: "Oddish", 44: "Gloom", 45: "Vileplume",
    46: "Paras", 47: "Parasect", 48: "Venonat", 49: "Venomoth", 50: "Diglett",
    51: "Dugtrio", 52: "Meowth", 53: "Persian", 54: "Psyduck", 55: "Golduck",
    56: "Mankey", 57: "Primeape", 58: "Growlithe", 59: "Arcanine", 60: "Poliwag",
    61: "Poliwhirl", 62: "Poliwrath", 63: "Abra", 64: "Kadabra", 65: "Alakazam",
    66: "Machop", 67: "Machoke", 68: "Machamp", 69: "Bellsprout", 70: "Weepinbell",
    71: "Victreebel", 72: "Tentacool", 73: "Tentacruel", 74: "Geodude", 75: "Graveler",
    76: "Golem", 77: "Ponyta", 78: "Rapidash", 79: "Slowpoke", 80: "Slowbro",
    81: "Magnemite", 82: "Magneton", 83: "Farfetch'd", 84: "Doduo", 85: "Dodrio",
    86: "Seel", 87: "Dewgong", 88: "Grimer", 89: "Muk", 90: "Shellder",
    91: "Cloyster", 92: "Gastly", 93: "Haunter", 94: "Gengar", 95: "Onix",
    96: "Drowzee", 97: "Hypno", 98: "Krabby", 99: "Kingler", 100: "Voltorb",
    101: "Electrode", 102: "Exeggcute", 103: "Exeggutor", 104: "Cubone", 105: "Marowak",
    106: "Hitmonlee", 107: "Hitmonchan", 108: "Lickitung", 109: "Koffing", 110: "Weezing",
    111: "Rhyhorn", 112: "Rhydon", 113: "Chansey", 114: "Tangela", 115: "Kangaskhan",
    116: "Horsea", 117: "Seadra", 118: "Goldeen", 119: "Seaking", 120: "Staryu",
    121: "Starmie", 122: "Mr. Mime", 123: "Scyther", 124: "Jynx", 125: "Electabuzz",
    126: "Magmar", 127: "Pinsir", 128: "Tauros", 129: "Magikarp", 130: "Gyarados",
    131: "Lapras", 132: "Ditto", 133: "Eevee", 134: "Vaporeon", 135: "Jolteon",
    136: "Flareon", 137: "Porygon", 138: "Omanyte", 139: "Omastar", 140: "Kabuto",
    141: "Kabutops", 142: "Aerodactyl", 143: "Snorlax", 144: "Articuno", 145: "Zapdos",
    146: "Moltres", 147: "Dratini", 148: "Dragonair", 149: "Dragonite", 150: "Mewtwo",
    151: "Mew"
}

# Gen 2 Pokemon species names (continuing from Gen 1)
GEN2_SPECIES = {
    **GEN1_SPECIES,
    152: "Chikorita", 153: "Bayleef", 154: "Meganium", 155: "Cyndaquil", 156: "Quilava",
    157: "Typhlosion", 158: "Totodile", 159: "Croconaw", 160: "Feraligatr", 161: "Sentret",
    162: "Furret", 163: "Hoothoot", 164: "Noctowl", 165: "Ledyba", 166: "Ledian",
    167: "Spinarak", 168: "Ariados", 169: "Crobat", 170: "Chinchou", 171: "Lanturn",
    172: "Pichu", 173: "Cleffa", 174: "Igglybuff", 175: "Togepi", 176: "Togetic",
    177: "Natu", 178: "Xatu", 179: "Mareep", 180: "Flaaffy", 181: "Ampharos",
    182: "Bellossom", 183: "Marill", 184: "Azumarill", 185: "Sudowoodo", 186: "Politoed",
    187: "Hoppip", 188: "Skiploom", 189: "Jumpluff", 190: "Aipom", 191: "Sunkern",
    192: "Sunflora", 193: "Yanma", 194: "Wooper", 195: "Quagsire", 196: "Espeon",
    197: "Umbreon", 198: "Murkrow", 199: "Slowking", 200: "Misdreavus", 201: "Unown",
    202: "Wobbuffet", 203: "Girafarig", 204: "Pineco", 205: "Forretress", 206: "Dunsparce",
    207: "Gligar", 208: "Steelix", 209: "Snubbull", 210: "Granbull", 211: "Qwilfish",
    212: "Scizor", 213: "Shuckle", 214: "Heracross", 215: "Sneasel", 216: "Teddiursa",
    217: "Ursaring", 218: "Slugma", 219: "Magcargo", 220: "Swinub", 221: "Piloswine",
    222: "Corsola", 223: "Remoraid", 224: "Octillery", 225: "Delibird", 226: "Mantine",
    227: "Skarmory", 228: "Houndour", 229: "Houndoom", 230: "Kingdra", 231: "Phanpy",
    232: "Donphan", 233: "Porygon2", 234: "Stantler", 235: "Smeargle", 236: "Tyrogue",
    237: "Hitmontop", 238: "Smoochum", 239: "Elekid", 240: "Magby", 241: "Miltank",
    242: "Blissey", 243: "Raikou", 244: "Entei", 245: "Suicune", 246: "Larvitar",
    247: "Pupitar", 248: "Tyranitar", 249: "Lugia", 250: "Ho-Oh", 251: "Celebi"
}

# Pokemon types
TYPES = {
    0: "Normal", 1: "Fighting", 2: "Flying", 3: "Poison", 4: "Ground",
    5: "Rock", 6: "Bug", 7: "Ghost", 8: "Steel", 9: "Fire",
    10: "Water", 11: "Grass", 12: "Electric", 13: "Psychic", 14: "Ice",
    15: "Dragon", 16: "Dark"
}


class PokemonDecoder:
    """Decode Pokemon data and provide human-readable information"""

    @staticmethod
    def get_species_name(species_id: int, generation: int = 1) -> str:
        """Get Pokemon species name from ID"""
        species_map = GEN2_SPECIES if generation == 2 else GEN1_SPECIES
        return species_map.get(species_id, f"Unknown #{species_id}")

    @staticmethod
    def get_type_name(type_id: int) -> str:
        """Get type name from ID"""
        return TYPES.get(type_id, "Unknown")

    @staticmethod
    def decode_ivs(iv_data: int) -> Dict[str, int]:
        """Decode IV data from the packed format"""
        # IVs are stored in a special 16-bit format
        # Attack: bits 0-3, Defense: bits 4-7, Speed: bits 8-11, Special: bits 12-15
        return {
            "attack": (iv_data >> 0) & 0xF,
            "defense": (iv_data >> 4) & 0xF,
            "speed": (iv_data >> 8) & 0xF,
            "special": (iv_data >> 12) & 0xF
        }

    @staticmethod
    def is_shiny(trainer_id: int, iv_data: int, generation: int = 1) -> bool:
        """Determine if Pokemon is shiny"""
        if generation == 2:
            # Gen 2 shiny calculation
            ivs = PokemonDecoder.decode_ivs(iv_data)
            return (ivs["defense"] == 10 and
                    ivs["speed"] == 10 and
                    ivs["special"] == 10 and
                    ivs["attack"] in [2, 3, 6, 7, 10, 11, 14, 15])
        return False

    @staticmethod
    def decode_pokemon(data: Dict[str, Any]) -> Dict[str, Any]:
        """Decode a Pokemon data structure into human-readable format"""
        generation = int(data.get("gen", 1))

        decoded = {
            "generation": generation,
            "species_id": data.get("species", 0),
            "species_name": PokemonDecoder.get_species_name(
                data.get("species", 0), generation
            ),
            "nickname": data.get("nickname", ""),
            "ot_name": data.get("ot", ""),
            "trainer_id": data.get("trainer_id", 0),
            "level": data.get("level", 1),
            "exp": data.get("exp", 0),
            "timestamp": data.get("timestamp", 0),
        }

        # Add generation-specific fields
        if generation == 1:
            decoded.update({
                "hp": data.get("hp", 0),
                "attack": data.get("attack", 0),
                "defense": data.get("defense", 0),
                "speed": data.get("speed", 0),
                "special": data.get("special", 0),
            })
        else:  # Gen 2
            decoded.update({
                "held_item": data.get("held_item", 0),
                "friendship": data.get("friendship", 0),
            })

        return decoded

    @staticmethod
    def get_pokemon_display_name(pokemon: Dict[str, Any]) -> str:
        """Get display name for Pokemon (nickname or species)"""
        nickname = pokemon.get("nickname", "").strip()
        species_name = pokemon.get("species_name", "Unknown")

        if nickname and nickname != species_name:
            return f"{nickname} ({species_name})"
        return species_name

    @staticmethod
    def format_pokemon_summary(pokemon: Dict[str, Any]) -> str:
        """Format a Pokemon as a summary string"""
        decoded = PokemonDecoder.decode_pokemon(pokemon)
        name = PokemonDecoder.get_pokemon_display_name(decoded)

        return (f"Lv. {decoded['level']} {name} "
                f"(OT: {decoded['ot_name']}, ID: {decoded['trainer_id']:05d})")
