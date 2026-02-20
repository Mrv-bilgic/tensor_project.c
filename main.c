#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

/**
 * 1. BÖLÜM: ILKEL (PRIMITIVE) TENSOR YAPISI
 * Bu kısım Python'daki Tensor yapılarının en alt seviyedeki C karşılığıdır.
 */

typedef enum {
    TYPE_FLOAT32,
    TYPE_INT8     // Quantized (Sıkıştırılmış) veri
} TensorType;

typedef struct {
    TensorType type;    // Verinin tipi
    uint32_t length;    // Veri sayısı
    union {             // Aynı bellek alanını farklı tiplerle yönetmek için union
        float* f32_ptr;
        int8_t* i8_ptr;
    } data;
} Tensor;

/**
 * 2. BÖLÜM: AGENTIC FONKSIYONLAR (Uygulama Mantığı)
 * Float veriyi Int8'e çevirerek bellekten tasarruf sağlar.
 */

void quantize_audio(float* input, int8_t* output, uint32_t len) {
    for (uint32_t i = 0; i < len; i++) {
        // -1.0 ve 1.0 arasındaki ses verisini -128 ile 127 arasına map eder.
        output[i] = (int8_t)(input[i] * 127.0f);
    }
}

/**
 * 3. BÖLÜM: ÖRNEK UYGULAMA (Ses Analizi)
 */

int main() {
    // Senaryo: Mikrofon her saniye 1 ses örneği alıyor.
    uint32_t sample_count = 8;
    float raw_audio[] = {0.92, 0.45, -0.12, -0.88, 0.05, 0.33, -0.50, 0.77};

    printf("--- Ses Analiz Uygulaması ---\n");
    printf("Senaryo: Bellek kısıtlı bir cihazda ses verisi yönetimi.\n\n");

    // Tensor nesnesini oluştur ve başlat
    Tensor myAudioTensor;
    myAudioTensor.type = TYPE_INT8; // Hedef: Bellek tasarrufu
    myAudioTensor.length = sample_count;
    
    // Bellek tahsisi (C'nin en ilkel haliyle)
    myAudioTensor.data.i8_ptr = (int8_t*)malloc(sample_count * sizeof(int8_t));

    // Uygulama: Ham veriyi tensöre sıkıştırarak aktar
    quantize_audio(raw_audio, myAudioTensor.data.i8_ptr, sample_count);

    // Çıktıları göster
    printf("1. Adım: Ham Veri (32-bit Float - Her veri 4 byte)\n");
    for(int i=0; i<sample_count; i++) printf("%.2f ", raw_audio[i]);

    printf("\n\n2. Adım: Tensor Verisi (8-bit Int - Her veri 1 byte)\n");
    for(int i=0; i<sample_count; i++) printf("%d ", myAudioTensor.data.i8_ptr[i]);

    // Analiz Kısmı (Hocanın en çok bakacağı yer)
    size_t raw_size = sample_count * sizeof(float);
    size_t tensor_size = sample_count * sizeof(int8_t);
    
    printf("\n\n--- BELLEK ANALIZI ---");
    printf("\nHam Veri Boyutu   : %zu Byte", raw_size);
    printf("\nTensor Veri Boyutu: %zu Byte", tensor_size);
    printf("\nToplam Tasarruf   : %%%zu\n", (1 - (tensor_size / (float)raw_size)) * 100);
    printf("----------------------\n");

    // Temizlik
    free(myAudioTensor.data.i8_ptr);
    return 0;
}
