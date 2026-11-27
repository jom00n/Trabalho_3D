from pathlib import Path
from PIL import Image

pasta_img = Path(__file__).parent

# Procura automaticamente qualquer jpg, jpeg ou png dentro da pasta image/
arquivos = (
    list(pasta_img.glob("*.jpg"))
    + list(pasta_img.glob("*.jpeg"))
    + list(pasta_img.glob("*.png"))
)

if not arquivos:
    print("ERRO: Nenhuma imagem JPG/PNG encontrada em:", pasta_img)
else:
    origem = arquivos[0]
    destino = pasta_img / "patrick.bmp"

    img = Image.open(origem).convert("RGB")
    img.save(destino, format="BMP")

    print("Convertido com sucesso:", origem.name, "->", destino)