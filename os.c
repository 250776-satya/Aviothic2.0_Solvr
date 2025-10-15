// zeroind_secure_xor_hmac.c
// Prototype: XOR encryption + HMAC-SHA256 added to original Zeroind OS demo
// No external crypto libraries required (standalone SHA-256 implementation included)

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include <stdint.h>

// ----------------------------- Console helpers -----------------------------
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void typeEffect(const char *text, int delay) {
    for (int i = 0; text[i] != '\0'; i++) {
        printf("%c", text[i]);
        fflush(stdout);
        Sleep(delay);
    }
}

void dotsAnimation(const char *msg, int count) {
    printf("%s", msg);
    for (int i = 0; i < count; i++) {
        printf(".");
        fflush(stdout);
        Sleep(300);
    }
    printf("\n");
}

void playBeepSequence() {
    Beep(900, 120);
    Beep(1200, 120);
    Beep(1500, 180);
}

// ----------------------------- Boot UI -------------------------------------
void holoBoot() {
    system("cls");
    setColor(11);
    typeEffect(">> Initializing ZEROIND Defence Console\n", 25);
    Sleep(400);
    dotsAnimation(">> Booting Secure Kernel", 4);
    dotsAnimation(">> Activating Defence Grid Protocols", 4);
    dotsAnimation(">> Synchronizing AI Node: A.I.S.H.A", 3);
    dotsAnimation(">> Encrypting Communication Channel (simulated)", 3);
    setColor(10);
    typeEffect("\n[✓] System Integrity Check: PASSED\n", 25);
    setColor(14);
    typeEffect("[✓] AI Node A.I.S.H.A Online and Stable\n", 25);
    setColor(7);
    playBeepSequence();
    Sleep(1000);
    system("cls");
}

// ----------------------------- Haversine (distance) ------------------------
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double R = 6371.0;
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;
    lat1 = lat1 * M_PI / 180.0;
    lat2 = lat2 * M_PI / 180.0;
    double a = sin(dLat/2)*sin(dLat/2) + cos(lat1)*cos(lat2)*sin(dLon/2)*sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return R * c;
}

// ----------------------------- Alert UI ------------------------------------
void holoAlertUI(const char *id, double lat, double lon, double dist) {
    system("cls");
    setColor(12);
    printf("====================================================\n");
    printf("                !!! ZEROIND OS ALERT !!!\n");
    printf("====================================================\n");
    setColor(7);
    Sleep(300);
    printf("DEFENCE ID         : %s", id);
    printf("CURRENT POSITION   : lat = %.4lf, lon = %.4lf\n", lat, lon);
    printf("CONTROL NODE       : WESTERN COMMAND CR\n");
    printf("DISTANCE TO CR     : %.2lf km\n", dist);
    printf("----------------------------------------------------\n");
    setColor(14);
    printf("[Y] Send Encrypted Alert  |  [N] Abort Mission  -> ");
    setColor(7);
}

// ----------------------------- Transmission UI -----------------------------
void transmissionStartUI() {
    system("cls");
    setColor(11);
    typeEffect("\n> Establishing secure uplink to command center", 30);
    for (int i = 0; i < 5; i++) {
        printf(".");
        fflush(stdout);
        Sleep(400);
    }
    printf("\n");
}

// ----------------------------- Minimal SHA-256 ------------------------------
// Simple, public-domain style SHA-256 implementation for HMAC use.
// Note: This is for prototype/demo. For production, use vetted libraries.

typedef struct {
    uint32_t h[8];
    uint64_t length;
    uint8_t block[64];
    size_t block_len;
} sha256_ctx;

#define ROTR(x,n) (((x) >> (n)) | ((x) << (32 - (n))))
#define CH(x,y,z) (((x) & (y)) ^ (~(x) & (z)))
#define MAJ(x,y,z) (((x) & (y)) ^ ((x) & (z)) ^ ((y) & (z)))
#define BSIG0(x) (ROTR(x,2) ^ ROTR(x,13) ^ ROTR(x,22))
#define BSIG1(x) (ROTR(x,6) ^ ROTR(x,11) ^ ROTR(x,25))
#define SSIG0(x) (ROTR(x,7) ^ ROTR(x,18) ^ ((x) >> 3))
#define SSIG1(x) (ROTR(x,17) ^ ROTR(x,19) ^ ((x) >> 10))

static const uint32_t K[64] = {
  0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
  0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
  0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
  0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
  0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
  0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
  0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
  0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
};

void sha256_init(sha256_ctx *s) {
    s->h[0]=0x6a09e667; s->h[1]=0xbb67ae85; s->h[2]=0x3c6ef372; s->h[3]=0xa54ff53a;
    s->h[4]=0x510e527f; s->h[5]=0x9b05688c; s->h[6]=0x1f83d9ab; s->h[7]=0x5be0cd19;
    s->length = 0;
    s->block_len = 0;
}

void sha256_transform(sha256_ctx *s, const uint8_t *block) {
    uint32_t w[64];
    for (int t = 0; t < 16; ++t) {
        w[t] = (block[t*4] << 24) | (block[t*4+1] << 16) | (block[t*4+2] << 8) | (block[t*4+3]);
    }
    for (int t = 16; t < 64; ++t) {
        w[t] = SSIG1(w[t-2]) + w[t-7] + SSIG0(w[t-15]) + w[t-16];
    }
    uint32_t a=s->h[0], b=s->h[1], c=s->h[2], d=s->h[3], e=s->h[4], f=s->h[5], g=s->h[6], h=s->h[7];
    for (int t = 0; t < 64; ++t) {
        uint32_t T1 = h + BSIG1(e) + CH(e,f,g) + K[t] + w[t];
        uint32_t T2 = BSIG0(a) + MAJ(a,b,c);
        h = g; g = f; f = e; e = d + T1; d = c; c = b; b = a; a = T1 + T2;
    }
    s->h[0]+=a; s->h[1]+=b; s->h[2]+=c; s->h[3]+=d; s->h[4]+=e; s->h[5]+=f; s->h[6]+=g; s->h[7]+=h;
}

void sha256_update(sha256_ctx *s, const uint8_t *data, size_t len) {
    s->length += (uint64_t)len * 8;
    size_t offset = 0;
    if (s->block_len) {
        size_t need = 64 - s->block_len;
        if (len < need) {
            memcpy(s->block + s->block_len, data, len);
            s->block_len += len;
            return;
        }
        memcpy(s->block + s->block_len, data, need);
        sha256_transform(s, s->block);
        offset += need;
        s->block_len = 0;
    }
    while (offset + 64 <= len) {
        sha256_transform(s, data + offset);
        offset += 64;
    }
    if (offset < len) {
        s->block_len = len - offset;
        memcpy(s->block, data + offset, s->block_len);
    }
}

void sha256_final(sha256_ctx *s, uint8_t out[32]) {
    size_t i = s->block_len;
    s->block[i++] = 0x80;
    if (i > 56) {
        while (i < 64) s->block[i++] = 0x00;
        sha256_transform(s, s->block);
        i = 0;
    }
    while (i < 56) s->block[i++] = 0x00;
    uint64_t len_be = (s->length);
    // append length in bits as big-endian
    for (int j = 7; j >= 0; --j) {
        s->block[56 + (7-j)] = (uint8_t)((len_be >> (j*8)) & 0xFF);
    }
    sha256_transform(s, s->block);
    for (int t = 0; t < 8; ++t) {
        out[t*4]   = (s->h[t] >> 24) & 0xFF;
        out[t*4+1] = (s->h[t] >> 16) & 0xFF;
        out[t*4+2] = (s->h[t] >> 8) & 0xFF;
        out[t*4+3] = (s->h[t]) & 0xFF;
    }
}

// ----------------------------- HMAC-SHA256 ---------------------------------
void hmac_sha256(const uint8_t *key, size_t keylen,
                 const uint8_t *data, size_t datalen,
                 uint8_t out[32]) {
    uint8_t k_ipad[64];
    uint8_t k_opad[64];
    uint8_t keyblock[64];
    memset(keyblock, 0, 64);
    if (keylen > 64) {
        // key = SHA256(key)
        sha256_ctx ctx;
        sha256_init(&ctx);
        sha256_update(&ctx, key, keylen);
        uint8_t tmp[32];
        sha256_final(&ctx, tmp);
        memcpy(keyblock, tmp, 32);
    } else {
        memcpy(keyblock, key, keylen);
    }
    for (int i = 0; i < 64; ++i) {
        k_ipad[i] = keyblock[i] ^ 0x36;
        k_opad[i] = keyblock[i] ^ 0x5c;
    }
    sha256_ctx ctx;
    sha256_init(&ctx);
    sha256_update(&ctx, k_ipad, 64);
    sha256_update(&ctx, data, datalen);
    uint8_t inner_hash[32];
    sha256_final(&ctx, inner_hash);

    sha256_init(&ctx);
    sha256_update(&ctx, k_opad, 64);
    sha256_update(&ctx, inner_hash, 32);
    sha256_final(&ctx, out);
}

// ----------------------------- XOR Encryption ------------------------------
void xor_encrypt(const uint8_t *key, size_t keylen,
                 const uint8_t *in, size_t inlen,
                 uint8_t *out) {
    for (size_t i = 0; i < inlen; ++i) {
        out[i] = in[i] ^ key[i % keylen];
    }
}

// Helper: print bytes as hex
void print_hex(const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; ++i) {
        printf("%02x", data[i]);
    }
}

// ----------------------------- Transmission (integrated) --------------------
void transmissionEffect_and_secure_send(const char *message, const uint8_t *symkey, size_t symkeylen, const uint8_t *hmac_key, size_t hmac_keylen) {
    transmissionStartUI();
    setColor(11);
    printf("\n> Encrypting message with XOR (prototype) and attaching HMAC-SHA256...\n");
    size_t msglen = strlen(message);
    uint8_t *cipher = (uint8_t *)malloc(msglen);
    xor_encrypt(symkey, symkeylen, (const uint8_t*)message, msglen, cipher);

    uint8_t hmac[32];
    hmac_sha256(hmac_key, hmac_keylen, cipher, msglen, hmac);

    Sleep(800);
    setColor(10);
    printf("\n[✓] MESSAGE ENCRYPTED (XOR) & HMAC GENERATED (SHA-256)\n");
    printf("[✓] TRANSMITTING TO NEAREST CONTROL ROOM (simulated)...\n");
    Sleep(700);
    playBeepSequence();
    Sleep(400);

    // Show what would be sent (hex) in UI (for demo)
    setColor(7);
    printf("\n--- TRANSMITTED PAYLOAD (HEX, simulated) ---\n");
    printf("CIPHER: ");
    print_hex(cipher, msglen);
    printf("\nHMAC  : ");
    print_hex(hmac, 32);
    printf("\n-------------------------------------------\n");

    // Save to alert.txt (encrypted hex + hmac + metadata)
    FILE *file = fopen("alert.txt", "w");
    if (file) {
        fprintf(file, "==================== ZEROIND OS ALERT (ENCRYPTED) ====================\n");
        fprintf(file, "PLAINTEXT (for demo) : %s\n", message);
        fprintf(file, "CIPHER_HEX           : ");
        for (size_t i = 0; i < msglen; ++i) fprintf(file, "%02x", cipher[i]);
        fprintf(file, "\nHMAC_HEX             : ");
        for (int i = 0; i < 32; ++i) fprintf(file, "%02x", hmac[i]);
        fprintf(file, "\nSTATUS               : ENCRYPTED ALERT SENT (SIMULATED)\n");
        fprintf(file, "=====================================================================\n");
        fclose(file);
    }

    free(cipher);
}

// ----------------------------- Main Program --------------------------------
int main() {
    holoBoot();

    char personID[50];
    int choice;
    double lat, lon;
    double control_lat = 29.5, control_lon = 76.9;
    double distance;

    // Prototype symmetric key (for XOR) and HMAC key for demo
    // In real system: keys must be provisioned securely (secure element / PKI)
    uint8_t demo_symkey[] = "demo_xor_key_2025";     // example symmetric key (kept short)
    uint8_t demo_hmac_key[] = "demo_hmac_key_2025_very_secure"; // HMAC key

    setColor(11);
    printf("====================================================\n");
    printf("          WELCOME TO ZEROIND OS (secure demo)\n");
    printf("====================================================\n\n");
    setColor(7);

    printf("Enter Defence Personnel ID / Name (press Enter for 'SOLDIER1'): ");
    fgets(personID, sizeof(personID), stdin);
    if (personID[0] == '\n') strcpy(personID, "SOLDIER1\n");

    printf("\nSelect Location Source:\n");
    printf("1) Enter coordinates manually\n");
    printf("2) Send Automatically [default]\n");
    printf("Choice -> ");
    if (scanf("%d", &choice) != 1) choice = 2;
    // consume newline left by scanf
    int c; while ((c = getchar()) != '\n' && c != EOF);

    if (choice == 1) {
        printf("\nEnter Latitude  : ");
        scanf("%lf", &lat);
        printf("Enter Longitude : ");
        scanf("%lf", &lon);
        // consume newline
        while ((c = getchar()) != '\n' && c != EOF);
    } else {
        lat = 29.0000;
        lon = 76.5000;
    }

    distance = calculateDistance(lat, lon, control_lat, control_lon);
    holoAlertUI(personID, lat, lon, distance);

    char send;
    if (scanf(" %c", &send) != 1) send = 'N';

    if (send == 'Y' || send == 'y') {
        // build plaintext message
        char message[512];
        // strip newline from personID if any
        char pid_clean[64];
        strncpy(pid_clean, personID, sizeof(pid_clean)-1);
        pid_clean[sizeof(pid_clean)-1] = '\0';
        // remove trailing newline
        size_t pl = strlen(pid_clean);
        if (pl > 0 && pid_clean[pl-1] == '\n') pid_clean[pl-1] = '\0';

        snprintf(message, sizeof(message), "ID:%s;LAT:%.4lf;LON:%.4lf;DIST:%.2lfkm;TS:%llu", pid_clean, lat, lon, distance, (unsigned long long)time(NULL));

        transmissionEffect_and_secure_send(message, demo_symkey, strlen((char*)demo_symkey), demo_hmac_key, strlen((char*)demo_hmac_key));

    } else {
        setColor(12);
        printf("\n[MISSION ABORTED BY USER]\n");
        Beep(500, 300);
    }

    setColor(11);
    printf("\nPress Enter to exit system...");
    getchar(); // wait for newline
    return 0;
}