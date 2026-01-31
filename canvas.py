import serial
import threading
import pygame
import sys
import time

# Set up UART
SERIAL_PORT = "/dev/tty.usbmodemSDA6C301E091"
BAUD_RATE = 9600
# ser = serial.Serial(SERIAL_PORT, BAUD_RATE)


# Set up Pygame
ROWS = 14
COLS = 17
CELL_SIZE = 55
PALETTE_WIDTH = 100
WIDTH = COLS * CELL_SIZE + PALETTE_WIDTH
HEIGHT = ROWS * CELL_SIZE
BACKGROUND_COLOR = (30, 30, 30)

RAINBOW_COLORS = [
    (255, 0, 0),      # Red
    (255, 127, 0),    # Orange
    (255, 255, 0),    # Yellow
    (0, 255, 0),      # Green
    (0, 0, 255),      # Blue
    (148, 0, 211),    # Violet (Purple)
    (255, 255, 255)   # White
]

COLOR_CHAR_MAP = {
    (255, 0, 0): "r",
    (255, 127, 0): "o",
    (255, 255, 0): "y",
    (0, 255, 0): "g",
    (0, 0, 255): "b",
    (148, 0, 211): "p",
    (255, 255, 255): "w"
}

pygame.init()
screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("LED Canvas")

grid_colors = [[BACKGROUND_COLOR for _ in range(COLS)] for _ in range(ROWS)]
selected_color = RAINBOW_COLORS[0]

left_click_start = None
left_click_mode = None  

def draw_grid():
    for row in range(ROWS):
        for col in range(COLS):
            color = grid_colors[row][col]
            rect = pygame.Rect(col * CELL_SIZE + PALETTE_WIDTH, row * CELL_SIZE, CELL_SIZE, CELL_SIZE)
            pygame.draw.rect(screen, color, rect)
            pygame.draw.rect(screen, (50, 50, 50), rect, 1)

def draw_palette():
    for i, color in enumerate(RAINBOW_COLORS):
        rect = pygame.Rect(10, i * 50 + 10, 80, 40)
        pygame.draw.rect(screen, color, rect)
        pygame.draw.rect(screen, (255, 255, 255), rect, 2)

def get_cell_at_pos(pos):
    x, y = pos
    if x < PALETTE_WIDTH:
        return None, None
    col = (x - PALETTE_WIDTH) // CELL_SIZE
    row = y // CELL_SIZE
    if 0 <= row < ROWS and 0 <= col < COLS:
        return row, col
    return None, None

def get_palette_index(pos):
    x, y = pos
    if x > PALETTE_WIDTH:
        return None
    index = y // 50
    if 0 <= index < len(RAINBOW_COLORS):
        return index
    return None

def grid_to_uart_stream():
    stream = ""
    for row_index, row in enumerate(grid_colors):
        if row_index % 2 == 0:
            for color in row:
                char = COLOR_CHAR_MAP.get(color, " ") if color != BACKGROUND_COLOR else " "
                stream += char
        else:
            for color in reversed(row):
                char = COLOR_CHAR_MAP.get(color, " ") if color != BACKGROUND_COLOR else " "
                stream += char

    if len(stream) < 238:
        stream += " " * (238 - len(stream))
    else:
        stream = stream[:238]

    return stream

def main():
    global left_click_start, left_click_mode
    clock = pygame.time.Clock()
    last_send_time = time.time()

    print("=== LED Canvas Paint! ===")
    print("Left Click quick = Paint | Left Hold = Erase | Dragging works | Right Click always erase")

    while True:
        screen.fill((20, 20, 20))
        draw_palette()
        draw_grid()

        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                pygame.quit()
                ser.close()
                sys.exit()

            elif event.type == pygame.MOUSEBUTTONDOWN:
                if event.button == 1:
                    palette_index = get_palette_index(event.pos)
                    if palette_index is not None:
                        selected_color = RAINBOW_COLORS[palette_index]
                        #print(f"[PALETTE] Selected color index {palette_index}")
                    else:
                        left_click_start = time.time()
                        left_click_mode = None  
                elif event.button == 3:
                    row, col = get_cell_at_pos(event.pos)
                    if row is not None:
                        grid_colors[row][col] = BACKGROUND_COLOR

            elif event.type == pygame.MOUSEBUTTONUP:
                if event.button == 1 and left_click_start is not None:
                    hold_time = time.time() - left_click_start
                    if left_click_mode is None:
                        row, col = get_cell_at_pos(pygame.mouse.get_pos())
                        if row is not None:
                            if hold_time >= 0.2:
                                grid_colors[row][col] = BACKGROUND_COLOR
                                #print("[ACTION] Erased by hold")
                            else:
                                grid_colors[row][col] = selected_color
                                #print("[ACTION] Painted by click")
                    left_click_start = None
                    left_click_mode = None

        # Drag painting
        mouse_buttons = pygame.mouse.get_pressed()
        pos = pygame.mouse.get_pos()
        row, col = get_cell_at_pos(pos)

        if row is not None:
            if mouse_buttons[2]:
                grid_colors[row][col] = BACKGROUND_COLOR  
            elif mouse_buttons[0] and left_click_start is not None:
                hold_time = time.time() - left_click_start

                if left_click_mode is None:
                    if hold_time >= 0.2:
                        left_click_mode = "erase"
                    else:
                        left_click_mode = "paint"

                if left_click_mode == "paint":
                    grid_colors[row][col] = selected_color
                elif left_click_mode == "erase":
                    grid_colors[row][col] = BACKGROUND_COLOR

        current_time = time.time()
        # if current_time - last_send_time >= 1.0:
        #     payload = grid_to_uart_stream()
        #     ser.write(payload.encode())
        #     #print(f"[UART] Sent {len(payload)} bytes to MCU.")
        #     last_send_time = current_time

        pygame.display.flip()
        clock.tick(60)

if __name__ == "__main__":
    main()
