fn decode_audio_data(wav_data: &[u8]) {
    if wav_data.len() < 44 {
        // WAV header is at least 44 bytes
        return;
    }

    // Read audio data size from the WAV header
    let audio_data_size = u32::from_le_bytes([wav_data[40], wav_data[41], wav_data[42], wav_data[43]]);
    if audio_data_size as usize + 44 > wav_data.len() {
        // Prevent out-of-bounds read
        println!("Audio data size exceeds WAV size");
        return;
    }

    // Allocate buffer for audio data
    let audio_buffer = vec![0u8; audio_data_size as usize];
    
    // Copy audio data safely
    if audio_data_size as usize <= wav_data.len() - 44 {
        audio_buffer.copy_from_slice(&wav_data[44..44 + audio_data_size as usize]);
    } else {
        println!("Audio data size is invalid");
        return;
    }

    // Process audio data...
}

fn main() {
    // Simulated WAV data
    let wav_data = vec![0u8; 50]; // Example WAV data
    decode_audio_data(&wav_data);
}
