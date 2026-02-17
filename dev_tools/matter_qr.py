import io

import cairosvg
import qrcode
from PIL import Image, ImageDraw, ImageFont

def format_manual_code(code: str) -> str:
    """Format 11-digit manual code as XXXX-XXX-XXXX"""
    digits = "".join(filter(str.isdigit, code))
    if len(digits) != 11:
        return code  # fallback if unexpected length
    return f"{digits[:4]}-{digits[4:7]}-{digits[7:]}"

def load_svg_logo(svg_path: str, target_width: int) -> Image.Image:
    """Convert SVG logo to PIL image at desired width"""
    png_bytes = cairosvg.svg2png(url=svg_path, output_width=target_width)
    return Image.open(io.BytesIO(png_bytes)).convert("RGBA")

svg_logo_path = "./Logo_of_Matter_connectivity_standard.svg"


def generate_matter_qr_code_img(qr_code_data: str, manual_code: str, filename: str = "matter_qr.png"):
    formatted_code = format_manual_code(manual_code)

    # ---- Generate QR ----
    qr = qrcode.QRCode(
        error_correction=qrcode.constants.ERROR_CORRECT_Q,
        box_size=11,
        border=2,
    )
    qr.add_data(qr_code_data)
    qr.make(fit=True)

    qr_img = qr.make_image(fill_color="black", back_color="white").convert("RGB")

    # ---- Label size ----
    width = 420
    height = 560

    label = Image.new("RGB", (width, height), (255, 255, 255))
    draw = ImageDraw.Draw(label)

    # ---- Rounded outer border ----
    border_radius = 40
    border_width = 6

    draw.rounded_rectangle(
        (0, 0, width - 1, height - 1),
        radius=border_radius,
        outline="black",
        width=border_width,
        fill=(255, 255, 255),
    )

    # ---- Load fonts ----
    try:
        code_font = ImageFont.truetype("csaf.ttf", 44)
    except:
        code_font = ImageFont.load_default()

    # ---- Load SVG logo ----
    try:
        logo = load_svg_logo(svg_logo_path, 320)
        logo_x = (width - logo.width) // 2
        label.paste(logo, (logo_x, 50), logo)
    except Exception as e:
        print("Logo load failed:", e)

    # ---- Paste QR ----
    qr_x = (width - qr_img.width) // 2
    qr_y = 140
    label.paste(qr_img, (qr_x, qr_y))

    # ---- Manual code text ----
    bbox = draw.textbbox((0, 0), formatted_code, font=code_font)
    text_x = (width - bbox[2]) // 2
    text_y = qr_y + qr_img.height + 10

    draw.text(
        (text_x, text_y),
        formatted_code,
        fill=(30, 30, 30),
        font=code_font,
    )

    # ---- Save ----
    label.save(filename)