fn form_set_ad_info_details(ad_name: &str, sms_password: &str, sms_account: &str,
                            weixin_account: &str, weixin_name: &str,
                            sms_signature: &str, ad_redirect_url: &str,
                            ad_copy_right: &str, sms_content: &str,
                            ad_item_uid: &str) {
    let max_length = 256;
    
    // Safely truncate inputs to prevent overflow
    let buffer = format!(
        "Ad Info: {}, {}, {}, {}, {}, {}, {}, {}, {}, {}",
        &ad_name[..ad_name.len().min(max_length)],
        &sms_password[..sms_password.len().min(max_length)],
        &sms_account[..sms_account.len().min(max_length)],
        &weixin_account[..weixin_account.len().min(max_length)],
        &weixin_name[..weixin_name.len().min(max_length)],
        &sms_signature[..sms_signature.len().min(max_length)],
        &ad_redirect_url[..ad_redirect_url.len().min(max_length)],
        &ad_copy_right[..ad_copy_right.len().min(max_length)],
        &sms_content[..sms_content.len().min(max_length)],
        &ad_item_uid[..ad_item_uid.len().min(max_length)],
    );

    println!("{}", buffer);
}

fn main() {
    let input = "A".repeat(1023); // Simulating a large input
    form_set_ad_info_details(&input, &input, &input, &input, &input, &input, &input, &input, &input, &input);
}
