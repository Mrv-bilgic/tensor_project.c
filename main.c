#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

/**
 * BÖLÜM 1: TENSOR YAPISI VE BELLEK YÖNETİMİ
 * C dilindeki en ilkel (primitive) yapılar kullanılarak tasarlanmıştır.
 * 'union' yapısı, aynı bellek adresinin farklı tiplerce paylaşılmasını sağlar.
 */

typedef enum {
    TYPE_FLOAT32,
    TYPE_INT8
} TensorType;

typedef struct {
    TensorType type;
    uint32_t length;
    union {
        float* f32_ptr;
        int8_t* i8_ptr;
    } data;
} Tensor;

/**
 * BÖLÜM 2: QUANTIZATION (NİCEMLEME) ALGORİTMASI
 * Teknik: Linear Mapping - [f(x) = round(x * 127)]
 * Amaç: SRAM üzerindeki veri footprint'ini %75 oranında minimize etmek.
 */
void quantize_audio(float* input, int8_t* output, uint32_t len) {
    for (uint32_t i = 0; i < len; i++) {
        // Ham verinin 8-bit ayrık değer uzayına transformasyonu
        output[i] = (int8_t)(input[i] * 127.0f);
    }
}

int main() {
    // Örnek Senaryo: Mikrofondan alınan ham ses sinyalleri
    uint32_t sample_count = 8;
    float raw_audio[] = {0.92, 0.45, -0.12, -0.88, 0.05, 0.33, -0.50, 0.77};

    printf("=== Gömülü Sistem Mühendisliği: Dinamik Tensor Analiz Raporu ===\n\n");

    // Tensor nesnesinin başlatılması (Initialization)
    Tensor audioTensor;
    audioTensor.type = TYPE_INT8;
    audioTensor.length = sample_count;
    
    // Bellek tahsisi (Heap allocation)
    audioTensor.data.i8_ptr = (int8_t*)malloc(sample_count * sizeof(int8_t));

    /**
     * BÖLÜM 3: DEBUGGER ANALİZİ VE BELLEK İZLEME (MEMORY MONITORING)
     * Bu kısım, union yapısının bellek adres çakışmasını teknik olarak doğrular.
     */
    printf("[DEBUGGER ANALIZI]\n");
    printf("F32 Pointer Adresi: %p\n", (void*)audioTensor.data.f32_ptr);
    printf("I8 Pointer Adresi : %p\n", (void*)audioTensor.data.i8_ptr);
    
    if ((void*)audioTensor.data.f32_ptr == (void*)audioTensor.data.i8_ptr) {
        printf("DOGRULAMA: Pointer'lar ayni fiziksel adresi isaret etmektedir (Union Re-interpretation).\n\n");
    }

    // Nicemleme işleminin gerçekleştirilmesi
    quantize_audio(raw_audio, audioTensor.data.i8_ptr, sample_count);

    // Veri Dönüşüm Takibi (Data Transformation Tracking)
    printf("[QUANTIZATION DEMOSU]\n");
    printf("Raw (Float32)  ->  Quantized (Int8)\n");
    printf("------------------------------------\n");
    for(int i = 0; i < sample_count; i++) {
        printf("%.2f           ->  %3d\n", raw_audio[i], audioTensor.data.i8_ptr[i]);
    }

    /**
     * BÖLÜM 4: TEKNİK DEĞERLENDİRME
     * SRAM tasarruf analizi ve bellek footprint hesaplaması.
     */
    size_t f32_size = sample_count * sizeof(float);
    size_t i8_size = sample_count * sizeof(int8_t);
    
    printf("\n[BELLEK ANALIZI]\n");
    printf("Ham Veri Boyutu      : %zu Byte\n", f32_size);
    printf("Tensor Veri Boyutu   : %zu Byte\n", i8_size);
    printf("SRAM Tasarruf Orani  : %%%.0f\n", (1.0f - ((float)i8_size / f32_size)) * 100);
    printf("------------------------------------\n");

    // Bellek temizliği (Memory Cleanup)
    free(audioTensor.data.i8_ptr);
    return 0;
}
